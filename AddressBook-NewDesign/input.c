#include "input.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void trim(char *text)
{
    char *start = text;

    while (*start != '\0' && isspace((unsigned char)*start))
        start++;

    if (start != text)
        memmove(text, start, strlen(start) + 1);

    size_t len = strlen(text);
    while (len > 0 && isspace((unsigned char)text[len - 1]))
        text[--len] = '\0';
}

int readLine(char *buf, size_t size)
{
    if (size < 2)
        return -1;

    if (fgets(buf, (int)size, stdin) == NULL)
        return 0;

    size_t len = strlen(buf);

    if (len > 0 && buf[len - 1] == '\n')
    {
        buf[--len] = '\0';
        if (len > 0 && buf[len - 1] == '\r')
            buf[--len] = '\0';
        return 1;
    }

    /* fgets stopped because of EOF: this is the last, unterminated line. */
    if (feof(stdin))
        return 1;

    /* The line is longer than the buffer: throw away the remainder. */
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    return -1;
}

int readInt(const char *prompt, int *out)
{
    char line[INPUT_MAX];

    for (;;)
    {
        fputs(prompt, stdout);
        fflush(stdout);

        int result = readLine(line, sizeof line);
        if (result == 0)
            return 0;
        if (result < 0)
        {
            printf("Input is too long, please try again.\n");
            continue;
        }

        char *end = NULL;
        errno = 0;
        long value = strtol(line, &end, 10);

        while (end != NULL && *end != '\0' && isspace((unsigned char)*end))
            end++;

        if (end != line && *end == '\0' && errno == 0 &&
            value >= INT_MIN && value <= INT_MAX)
        {
            *out = (int)value;
            return 1;
        }

        printf("Invalid input, please enter a whole number.\n");
    }
}

int readText(const char *prompt, char *buf, size_t cap)
{
    char line[INPUT_MAX];

    if (cap == 0)
        return 0;

    for (;;)
    {
        fputs(prompt, stdout);
        fflush(stdout);

        int result = readLine(line, sizeof line);
        if (result == 0)
            return 0;
        if (result < 0)
        {
            printf("Input is too long (maximum %d characters).\n", INPUT_MAX - 2);
            continue;
        }

        trim(line);

        if (line[0] == '\0')
        {
            printf("Input cannot be empty, please try again.\n");
            continue;
        }

        if (strlen(line) >= cap)
        {
            printf("Input is too long (maximum %zu characters).\n", cap - 1);
            continue;
        }

        memcpy(buf, line, strlen(line) + 1);
        return 1;
    }
}
