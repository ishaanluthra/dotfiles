/* omega-overlay: click-through "Claude is working" overlay (X11, Xlib+Xrender+Xft).
 * daemon: omega-overlay daemon   (auto-started by show)
 * client: omega-overlay show|status|need|hide [--id SID] [text...]
 * env: OMEGA_OVERLAY=0 disables. */
#define _GNU_SOURCE
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/extensions/Xrender.h>
#include <X11/extensions/Xfixes.h>
#include <X11/extensions/shape.h>
#include <X11/Xft/Xft.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <poll.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <errno.h>

#define T 6              /* strip thickness: 2px core + halo */
#define FRAME_MS 33
#define FADE_IN 150.0
#define FADE_OUT 250.0
#define EXPIRE_MS (20L * 60 * 1000)
#define MAXS 32
#define PAD 12
#define MARGIN 14

static const double ACC[3] = {0x9f, 0xe3, 0xff};
static const double BG[3] = {0x11, 0x12, 0x12};
static const double BORDER[3] = {0x3a, 0x3c, 0x3c};
static const double DIM[3] = {0x8a, 0x8d, 0x8d};
static const double PROF[T] = {1.0, 1.0, 0.40, 0.22, 0.12, 0.06};

/* ---------- paths / client ---------- */
static char dirp[80], sockp[104], lockp[104];

static void paths(void)
{
	const char *r = getenv("XDG_RUNTIME_DIR");
	if (r && *r) snprintf(dirp, sizeof dirp, "%s/omega", r);
	else snprintf(dirp, sizeof dirp, "/tmp/omega-%d", (int)getuid());
	snprintf(sockp, sizeof sockp, "%s/sock", dirp);
	snprintf(lockp, sizeof lockp, "%s/lock", dirp);
}

static int sendmsg_to(const char *msg, size_t n)
{
	struct sockaddr_un a = {.sun_family = AF_UNIX};
	int fd = socket(AF_UNIX, SOCK_DGRAM | SOCK_CLOEXEC, 0), ok;
	if (fd < 0) return -1;
	snprintf(a.sun_path, sizeof a.sun_path, "%s", sockp);
	ok = sendto(fd, msg, n, 0, (struct sockaddr *)&a, sizeof a) == (ssize_t)n ? 0 : -1;
	close(fd);
	return ok;
}

static void spawn_daemon(void)
{
	char exe[512];
	ssize_t n = readlink("/proc/self/exe", exe, sizeof exe - 1);
	if (n <= 0) return;
	exe[n] = 0;
	if (fork() == 0) {
		int dn;
		setsid();
		dn = open("/dev/null", O_RDWR);
		if (dn >= 0) { dup2(dn, 0); dup2(dn, 1); dup2(dn, 2); }
		execl(exe, exe, "daemon", (char *)NULL);
		_exit(1);
	}
}

static int client(int argc, char **argv)
{
	const char *cmd = argv[1], *id = "-";
	char text[400] = "", msg[600];
	int i, o = 0;
	size_t n;
	const char *e = getenv("OMEGA_OVERLAY");
	if (e && !strcmp(e, "0")) return 0;
	for (i = 2; i < argc; i++) {
		if (!strcmp(argv[i], "--id") && i + 1 < argc) { id = argv[++i]; continue; }
		o += snprintf(text + o, sizeof text - o, "%s%s", o ? " " : "", argv[i]);
		if (o >= (int)sizeof text) { o = sizeof text - 1; break; }
	}
	for (char *p = text; *p; p++) if (*p == '\t' || *p == '\n') *p = ' ';
	n = snprintf(msg, sizeof msg, "%s\t%.60s\t%s", cmd, id, text);
	if (n >= sizeof msg) n = sizeof msg - 1;
	paths();
	if (sendmsg_to(msg, n) == 0) return 0;
	if (strcmp(cmd, "show")) return 0;	/* only show starts the daemon */
	spawn_daemon();
	for (i = 0; i < 60; i++) {
		usleep(20000);
		if (sendmsg_to(msg, n) == 0) return 0;
	}
	return 0;
}

/* ---------- state ---------- */
typedef struct { char id[64]; char text[256]; int need; long ts; } Sess;
static Sess ss[MAXS];
static int ns;

static long now_ms(void)
{
	struct timespec t;
	clock_gettime(CLOCK_MONOTONIC, &t);
	return t.tv_sec * 1000L + t.tv_nsec / 1000000L;
}

static int sfind(const char *id)
{
	for (int i = 0; i < ns; i++) if (!strcmp(ss[i].id, id)) return i;
	return -1;
}
static int slatest(void)
{
	int b = -1;
	for (int i = 0; i < ns; i++) if (b < 0 || ss[i].ts >= ss[b].ts) b = i;
	return b;
}
static void sdel(int i) { memmove(&ss[i], &ss[i + 1], (ns - i - 1) * sizeof ss[0]); ns--; }

static void handle(char *m)
{
	char *cmd = m, *id, *tx;
	int i;
	long now = now_ms();
	if (!(id = strchr(m, '\t'))) return;
	*id++ = 0;
	if (!(tx = strchr(id, '\t'))) return;
	*tx++ = 0;
	if (!strcmp(id, "-")) id = (char *)(!strcmp(cmd, "show") ? "default" : "");
	if (!strcmp(cmd, "show")) {
		if ((i = sfind(id)) < 0) {
			if (ns >= MAXS) sdel(0);
			i = ns++;
			snprintf(ss[i].id, sizeof ss[i].id, "%s", id);
		}
		snprintf(ss[i].text, sizeof ss[i].text, "%s", tx);
		ss[i].need = 0; ss[i].ts = now;
	} else if (!strcmp(cmd, "status") || !strcmp(cmd, "need")) {
		i = *id ? sfind(id) : slatest();
		if (i < 0) return;
		if (*tx) snprintf(ss[i].text, sizeof ss[i].text, "%s", tx);
		ss[i].need = cmd[0] == 'n'; ss[i].ts = now;
	} else if (!strcmp(cmd, "hide")) {
		if (!*id) ns = 0;
		else if ((i = sfind(id)) >= 0) sdel(i);
	}
}

/* ---------- X ---------- */
static Display *dpy;
static int scr, W, H;
static Window root;
static XVisualInfo vi;
static Colormap cmap;
static GC gc;
static XRenderPictFormat *pfmt;
static Window wstrip[4], wcard;
static XImage *img[4];
static Pixmap cpm;
static Picture cpic;
static XftDraw *cdraw;
static XftFont *f1, *f2;
static int cw, ch, mapped, dirty;
static char shown1[32], shown2[256];

static int xioerr(Display *d) { (void)d; _exit(0); }

static Window mkwin(void)
{
	XSetWindowAttributes a = {0};
	Window w;
	XserverRegion r;
	Atom st[3], A;
	long v = 1;
	a.override_redirect = True;
	a.colormap = cmap;
	a.border_pixel = 0;
	a.background_pixel = 0;
	a.event_mask = ExposureMask;
	w = XCreateWindow(dpy, root, 0, 0, 10, 10, 0, 32, InputOutput, vi.visual,
	                  CWOverrideRedirect | CWColormap | CWBorderPixel | CWBackPixel | CWEventMask, &a);
	r = XFixesCreateRegion(dpy, NULL, 0);	/* empty input region: click-through */
	XFixesSetWindowShapeRegion(dpy, w, ShapeInput, 0, 0, r);
	XFixesDestroyRegion(dpy, r);
	st[0] = XInternAtom(dpy, "_NET_WM_STATE_ABOVE", False);
	st[1] = XInternAtom(dpy, "_NET_WM_STATE_SKIP_TASKBAR", False);
	st[2] = XInternAtom(dpy, "_NET_WM_STATE_SKIP_PAGER", False);
	XChangeProperty(dpy, w, XInternAtom(dpy, "_NET_WM_STATE", False), XA_ATOM, 32, PropModeReplace, (unsigned char *)st, 3);
	A = XInternAtom(dpy, "_NET_WM_WINDOW_TYPE_NOTIFICATION", False);
	XChangeProperty(dpy, w, XInternAtom(dpy, "_NET_WM_WINDOW_TYPE", False), XA_ATOM, 32, PropModeReplace, (unsigned char *)&A, 1);
	XChangeProperty(dpy, w, XInternAtom(dpy, "_COMPTON_SHADOW", False), XA_CARDINAL, 32, PropModeReplace, (unsigned char *)&v, 1);
	return w;
}

static XRenderColor mk(const double *c, double a)	/* straight rgb 0..255 -> premultiplied */
{
	XRenderColor x;
	if (a < 0) a = 0;
	if (a > 1) a = 1;
	x.red = c[0] / 255.0 * a * 65535; x.green = c[1] / 255.0 * a * 65535;
	x.blue = c[2] / 255.0 * a * 65535; x.alpha = a * 65535;
	return x;
}

static unsigned pack(double r, double g, double b, double a)
{
	if (a > 1) a = 1;
	if (a < 0) a = 0;
	return ((unsigned)(a * 255) << 24) | ((unsigned)(r * a) << 16) | ((unsigned)(g * a) << 8) | (unsigned)(b * a);
}

static void strip_geom(int i, int *x, int *y, int *w, int *h)
{
	switch (i) {
	case 0: *x = 0; *y = 0; *w = W; *h = T; break;
	case 1: *x = 0; *y = H - T; *w = W; *h = T; break;
	case 2: *x = 0; *y = T; *w = T; *h = H - 2 * T; break;
	default: *x = W - T; *y = T; *w = T; *h = H - 2 * T;
	}
}

static void layout_screen(void)
{
	Window r; int x, y; unsigned w, h, b, d;
	XGetGeometry(dpy, root, &r, &x, &y, &w, &h, &b, &d);
	if ((int)w == W && (int)h == H && img[0]) return;
	W = w; H = h;
	for (int i = 0; i < 4; i++) {
		int sx, sy, sw, sh;
		strip_geom(i, &sx, &sy, &sw, &sh);
		if (img[i]) XDestroyImage(img[i]);
		img[i] = XCreateImage(dpy, vi.visual, 32, ZPixmap, 0, calloc((size_t)sw * sh, 4), sw, sh, 32, 0);
		XMoveResizeWindow(dpy, wstrip[i], sx, sy, sw, sh);
	}
}

static double inten(double s, double head, double P)
{
	double d = fmod(head - s, P), x;
	if (d < 0) d += P;
	if (d >= 360) return 0;
	x = 1 - d / 360;
	return x * x;
}

static void draw_edges(double g, double br, double head)
{
	double P = 2.0 * (W + H), base = 0.22 + 0.38 * br;
	for (int i = 0; i < 4; i++) {
		int sx, sy, sw, sh;
		unsigned *px = (unsigned *)img[i]->data;
		strip_geom(i, &sx, &sy, &sw, &sh);
		int n = i < 2 ? sw : sh;
		for (int c = 0; c < n; c++) {
			double s, k, a, m;
			switch (i) {
			case 0: s = c; break;
			case 1: s = W + H + (W - 1 - c); break;
			case 2: s = 2.0 * W + H + (H - 1 - (c + T)); break;
			default: s = W + (c + T);
			}
			k = inten(s, head, P);
			a = (base + 0.75 * k) * g;
			m = 0.55 * k;
			double r = ACC[0] + (255 - ACC[0]) * m, gr = ACC[1] + (255 - ACC[1]) * m, b = ACC[2] + (255 - ACC[2]) * m;
			for (int d = 0; d < T; d++) {
				unsigned p = pack(r, gr, b, a * PROF[d]);
				int depth = (i == 1) ? T - 1 - d : (i == 3) ? T - 1 - d : d;	/* outer = high alpha */
				if (i < 2) px[(size_t)(i == 0 ? d : T - 1 - d) * sw + c] = p;
				else px[(size_t)c * sw + depth] = p;
			}
		}
		XPutImage(dpy, wstrip[i], gc, img[i], 0, 0, 0, 0, sw, sh);
	}
}

static void cut(XftFont *f, char *s, int maxw)	/* ellipsis-truncate in place */
{
	XGlyphInfo e;
	size_t n = strlen(s);
	for (;;) {
		XftTextExtentsUtf8(dpy, f, (FcChar8 *)s, strlen(s), &e);
		if (e.xOff <= maxw || n == 0) return;
		do n--; while (n > 0 && (s[n] & 0xC0) == 0x80);
		s[n] = 0;
		if (n >= 3) { s[n - 1] = '.'; s[n - 2] = '.'; s[n - 3] = '.'; s[n] = 0; }
	}
}

static void relayout_card(const char *t1, const char *t2)
{
	XGlyphInfo e1, e2 = {0};
	int w2 = 0;
	snprintf(shown1, sizeof shown1, "%s", t1);
	snprintf(shown2, sizeof shown2, "%s", t2);
	cut(f2, shown2, 520 - 2 * PAD);
	XftTextExtentsUtf8(dpy, f1, (FcChar8 *)shown1, strlen(shown1), &e1);
	if (*shown2) { XftTextExtentsUtf8(dpy, f2, (FcChar8 *)shown2, strlen(shown2), &e2); w2 = e2.xOff; }
	cw = 2 * PAD + (e1.xOff + 12 + 3 * 8 > w2 ? e1.xOff + 12 + 3 * 8 : w2);
	if (cw < 180) cw = 180;
	ch = PAD + f1->height + (*shown2 ? 4 + f2->height : 0) + PAD;
	if (cpic) XRenderFreePicture(dpy, cpic);
	if (cpm) XFreePixmap(dpy, cpm);
	cpm = XCreatePixmap(dpy, wcard, cw, ch, 32);
	cpic = XRenderCreatePicture(dpy, cpm, pfmt, 0, NULL);
	XftDrawChange(cdraw, cpm);
	XMoveResizeWindow(dpy, wcard, W - MARGIN - cw, H - MARGIN - ch, cw, ch);
}

static void fillr(int op, XRenderColor c, int x, int y, int w, int h)
{
	XRenderFillRectangle(dpy, op, cpic, &c, x, y, w, h);
}

static void draw_card(double g, double dph, double pulse)
{
	XftColor xc;
	double bc[3];
	int bx;
	for (int i = 0; i < 3; i++) bc[i] = BORDER[i] + (ACC[i] - BORDER[i]) * pulse;
	fillr(PictOpSrc, mk(bc, g), 0, 0, cw, ch);
	fillr(PictOpSrc, mk(BG, 0.9 * g), 1, 1, cw - 2, ch - 2);
	xc.pixel = 0;
	xc.color = mk(ACC, g);
	XftDrawStringUtf8(cdraw, &xc, f1, PAD, PAD + f1->ascent, (FcChar8 *)shown1, strlen(shown1));
	if (*shown2) {
		xc.color = mk(DIM, g);
		XftDrawStringUtf8(cdraw, &xc, f2, PAD, PAD + f1->height + 4 + f2->ascent, (FcChar8 *)shown2, strlen(shown2));
	}
	bx = cw - PAD - 3 * 8 + 4;
	for (int k = 0; k < 3; k++) {
		double a = 0.2 + 0.8 * (0.5 + 0.5 * sin(2 * M_PI * (dph - k * 0.16)));
		fillr(PictOpOver, mk(ACC, a * g), bx + k * 8, PAD + f1->ascent - 6, 4, 4);
	}
	XCopyArea(dpy, cpm, wcard, gc, 0, 0, cw, ch, 0, 0);
}

static void setup_x(void)
{
	int ev, er;
	XSetWindowAttributes a;
	(void)a;
	if (!(dpy = XOpenDisplay(NULL))) exit(1);
	XSetIOErrorHandler(xioerr);
	scr = DefaultScreen(dpy); root = RootWindow(dpy, scr);
	if (!XMatchVisualInfo(dpy, scr, 32, TrueColor, &vi)) exit(1);
	if (!XFixesQueryExtension(dpy, &ev, &er) || !XRenderQueryExtension(dpy, &ev, &er)) exit(1);
	cmap = XCreateColormap(dpy, root, vi.visual, AllocNone);
	pfmt = XRenderFindVisualFormat(dpy, vi.visual);
	for (int i = 0; i < 4; i++) wstrip[i] = mkwin();
	wcard = mkwin();
	gc = XCreateGC(dpy, wcard, 0, NULL);
	f1 = XftFontOpenName(dpy, scr, "Hack:size=12");
	f2 = XftFontOpenName(dpy, scr, "Hack:size=10");
	if (!f1 || !f2) exit(1);
	cdraw = XftDrawCreate(dpy, root, vi.visual, cmap);	/* retargeted to the pixmap on layout */
}

static void map_all(void)
{
	layout_screen();
	for (int i = 0; i < 4; i++) XMapRaised(dpy, wstrip[i]);
	XMapRaised(dpy, wcard);
	mapped = 1;
}
static void unmap_all(void)
{
	for (int i = 0; i < 4; i++) XUnmapWindow(dpy, wstrip[i]);
	XUnmapWindow(dpy, wcard);
	XFlush(dpy);
	mapped = 0;
}

/* ---------- daemon ---------- */
static int daemon_main(void)
{
	int sfd, lfd;
	struct sockaddr_un a = {.sun_family = AF_UNIX};
	struct pollfd pf[2];
	double g = 0, head = 0, bph = 0, dph = 0, pulse = 0;
	long last = now_ms(), next = 0;
	char buf[700], t1[32] = "";
	paths();
	mkdir(dirp, 0700);
	chmod(dirp, 0700);
	lfd = open(lockp, O_CREAT | O_RDWR | O_CLOEXEC, 0600);
	if (lfd < 0 || flock(lfd, LOCK_EX | LOCK_NB)) return 0;	/* already running */
	unlink(sockp);
	sfd = socket(AF_UNIX, SOCK_DGRAM | SOCK_CLOEXEC | SOCK_NONBLOCK, 0);
	snprintf(a.sun_path, sizeof a.sun_path, "%s", sockp);
	if (sfd < 0 || bind(sfd, (struct sockaddr *)&a, sizeof a)) return 1;
	setup_x();
	pf[0] = (struct pollfd){sfd, POLLIN, 0};
	pf[1] = (struct pollfd){ConnectionNumber(dpy), POLLIN, 0};
	for (;;) {
		long now = now_ms();
		int want, need = 0, to = -1;
		if (mapped || ns) to = next > now ? (int)(next - now) : 0;
		poll(pf, 2, to);
		for (ssize_t n; (n = recv(sfd, buf, sizeof buf - 1, 0)) > 0;) {
			buf[n] = 0;
			if (!mapped && !ns) last = now_ms();
			handle(buf);
		}
		while (XPending(dpy)) {
			XEvent e;
			XNextEvent(dpy, &e);
			if (e.type == Expose) dirty = 1;
		}
		now = now_ms();
		for (int i = 0; i < ns; i++) if (now - ss[i].ts > EXPIRE_MS) sdel(i--);
		want = ns > 0;
		if (!want && !mapped) continue;
		if (now < next) continue;
		next = now + FRAME_MS;
		{
			double dt = now - last;
			double P = 2.0 * (W + H ? W + H : 3000), per;
			int li = -1;
			char t2[256] = "";
			last = now;
			if (dt > 100) dt = 100;
			for (int i = 0; i < ns; i++) {
				if (ss[i].need) need = 1;
				if (ss[i].need >= (li >= 0 ? ss[li].need : 0) && (li < 0 || ss[i].ts >= ss[li].ts || ss[i].need > ss[li].need)) li = i;
			}
			if (li >= 0) snprintf(t2, sizeof t2, "%s", ss[li].text);
			snprintf(t1, sizeof t1, "%s", need ? "\xce\xa9 needs you" : "\xce\xa9 working");
			g += want ? dt / FADE_IN : -dt / FADE_OUT;
			if (g > 1) g = 1;
			if (g <= 0 && !want) { g = 0; unmap_all(); continue; }
			if (!mapped) map_all();
			per = want ? (need ? 1600 : 3000) : 250;
			head += dt * P / per;
			if (head > P) head -= P * floor(head / P);
			bph += dt / (need ? 800 : 2000);
			dph += dt / (need ? 700 : 1400);
			pulse = need ? 0.5 + 0.5 * sin(2 * M_PI * bph) : 0;
			if (strcmp(t1, shown1) || strcmp(t2, shown2) || !cpm) relayout_card(t1, t2);
			draw_edges(g, 0.5 + 0.5 * sin(2 * M_PI * bph - M_PI / 2), head);
			draw_card(g, dph, pulse);
			XFlush(dpy);
			dirty = 0;
		}
	}
}

int main(int argc, char **argv)
{
	const char *e = getenv("OMEGA_OVERLAY");
	if (argc < 2) { fprintf(stderr, "usage: omega-overlay daemon | show|status|need|hide [--id SID] [text]\n"); return 2; }
	if (e && !strcmp(e, "0")) return 0;
	if (!strcmp(argv[1], "daemon")) return daemon_main();
	return client(argc, argv);
}
