#include "safeio.h"

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <string.h>

static void trim_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') s[len - 1] = '\0';
}

static void flush_stdin_if_needed(const char *buf) {
    for (const char *p = buf; *p; ++p) {
        if (*p == '\n') return;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { /* discard */ }
}

int is_in_range_int(int x, int min, int max) {
    return (x >= min && x <= max) ? 1 : 0;
}

SafeIOStatus parse_int(const char *s, int *out) {
    if (s == NULL || out == NULL) return SAFEIO_INVALID;

    errno = 0;
    char *endptr = NULL;
    long val = strtol(s, &endptr, 10);

    if (endptr == s) return SAFEIO_INVALID;

    while (*endptr == ' ' || *endptr == '\t') ++endptr;
    if (*endptr != '\0') return SAFEIO_INVALID;

    if (errno == ERANGE) return SAFEIO_OUT_OF_RANGE;
    if (val < INT_MIN || val > INT_MAX) return SAFEIO_OUT_OF_RANGE;

    *out = (int)val;
    return SAFEIO_OK;
}

SafeIOStatus read_int(const char *prompt, int *out, int min, int max) {
    if (out == NULL) return SAFEIO_INVALID;

    char buf[128];

    for (;;) {
        if (prompt) printf("%s", prompt);

        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return SAFEIO_EOF;
        }

        flush_stdin_if_needed(buf);
        trim_newline(buf);

        int val = 0;
        SafeIOStatus st = parse_int(buf, &val);
        if (st != SAFEIO_OK) {
            printf("Invalid number. Please try again.\n");
            continue;
        }

        if (!is_in_range_int(val, min, max)) {
            printf("Out of range. Please enter %d to %d.\n", min, max);
            continue;
        }

        *out = val;
        return SAFEIO_OK;
    }
}

SafeIOStatus read_string(const char *prompt, char *buf, size_t n) {
    if (buf == NULL || n < 2) return SAFEIO_INVALID;

    if (prompt) printf("%s", prompt);

    if (fgets(buf, n, stdin) == NULL) {
        return SAFEIO_EOF;
    }

    flush_stdin_if_needed(buf);
    trim_newline(buf);

    if (buf[0] == '\0') return SAFEIO_INVALID;
    return SAFEIO_OK;
}
