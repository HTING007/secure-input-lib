#ifndef SAFEIO_H
#define SAFEIO_H

#include <stddef.h>

typedef enum {
    SAFEIO_OK = 0,
    SAFEIO_INVALID = 1,
    SAFEIO_OUT_OF_RANGE = 2,
    SAFEIO_EOF = 3
} SafeIOStatus;

/* Parse string into int. */
SafeIOStatus parse_int(const char *s, int *out);

/* Return 1 if x is within [min, max], else 0. */
int is_in_range_int(int x, int min, int max);

/* Read int from stdin with prompt and range enforcement. */
SafeIOStatus read_int(const char *prompt, int *out, int min, int max);

/* Read line into buf (up to n-1 chars), NUL-terminated. */
SafeIOStatus read_string(const char *prompt, char *buf, size_t n);

#endif /* SAFEIO_H */
