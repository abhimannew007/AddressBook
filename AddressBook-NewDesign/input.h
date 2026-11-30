#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>

#define INPUT_MAX 256

/* Reads one line of input.
   1  -> line stored in buf
   0  -> end of input (EOF)
  -1  -> line was longer than buf; the excess was discarded          */
int readLine(char *buf, size_t size);

/* Prompts until the user enters a valid whole number.
   Returns 0 on end of input. */
int readInt(const char *prompt, int *out);

/* Prompts until the user enters a non-empty line that fits in cap
   (surrounding whitespace is trimmed). Returns 0 on end of input. */
int readText(const char *prompt, char *buf, size_t cap);

#endif /* INPUT_H */
