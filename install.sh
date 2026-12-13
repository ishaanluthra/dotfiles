#!/usr/bin/env bash
# Symlink dotfiles from this repo into $HOME. Idempotent.
set -euo pipefail

REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
STAMP="$(date +%F)"

link() {
  local src="$1" dst="$2"
  mkdir -p "$(dirname "$dst")"
  if [ -L "$dst" ]; then
    if [ "$(readlink "$dst")" = "$src" ]; then
      echo "ok      $dst"
      return
    fi
    rm "$dst"
  elif [ -e "$dst" ]; then
    mv "$dst" "$dst.bak-$STAMP"
    echo "backup  $dst -> $dst.bak-$STAMP"
  fi
  ln -s "$src" "$dst"
  echo "link    $dst -> $src"
}

for f in "$REPO"/bin/*; do
  link "$f" "$HOME/.local/bin/$(basename "$f")"
done

while IFS= read -r f; do
  rel="${f#"$REPO"/config/}"
  link "$f" "$HOME/.config/$rel"
done < <(find "$REPO/config" -type f | sort)

link "$REPO/xinitrc" "$HOME/.xinitrc"

cat <<EOF

Build and install the C trees (run these yourself):
  cd $REPO/dwm && make && sudo make install
  cd $REPO/dmenu && make && sudo make install
  cd $REPO/dwmblocks-async && make && sudo make install
EOF
