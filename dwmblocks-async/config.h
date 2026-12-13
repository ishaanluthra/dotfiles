#ifndef CONFIG_H
#define CONFIG_H

// String used to delimit block outputs in the status.
#define DELIMITER "   "

// Maximum number of Unicode characters that a block can output.
#define MAX_BLOCK_OUTPUT_LENGTH 400

// Control whether blocks are clickable.
#define CLICKABLE_BLOCKS 1

// Control whether a leading delimiter should be prepended to the status.
#define LEADING_DELIMITER 0

// Control whether a trailing delimiter should be appended to the status.
#define TRAILING_DELIMITER 0

// Define blocks for the status feed as X(icon, cmd, interval, signal).
#define BLOCKS(X)           \
    X("", "sb-ai", 0, 1)    \
    X("", "sb-cpu", 2, 2)   \
    X("", "sb-mem", 5, 3)   \
    X("", "sb-vol", 30, 4)  \
    X("", "sb-net", 10, 5)  \
    X("", "sb-clock", 30, 6)

#endif  // CONFIG_H
