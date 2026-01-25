#include <stdio.h>
#include "safeio.h"

static int tests_run = 0;
static int tests_failed = 0;

static void expect_ok(const char *s, int expected) {
    ++tests_run;
    int x = 0;
    SafeIOStatus st = parse_int(s, &x);

    if (st == SAFEIO_OK && x == expected) {
        printf("[PASS] \"%s\" -> %d\n", s, x);
    } else {
        ++tests_failed;
        printf("[FAIL] \"%s\" expected OK/%d, got st=%d x=%d\n", s, expected, st, x);
    }
}

static void expect_fail(const char *s) {
    ++tests_run;
    int x = 0;
    SafeIOStatus st = parse_int(s, &x);

    if (st != SAFEIO_OK) {
        printf("[PASS] \"%s\" rejected (st=%d)\n", s, st);
    } else {
        ++tests_failed;
        printf("[FAIL] \"%s\" expected reject, got %d\n", s, x);
    }
}

int main(void) {
    expect_ok("123", 123);
    expect_ok("  7", 7);                  /* if you support leading whitespace */
    expect_ok("42   ", 42);               /* trailing whitespace */
    expect_fail("12abc");                 /* junk after number */
    expect_fail("");                      /* empty string */
    expect_fail("999999999999999999999"); /* overflow */

    printf("\nSummary: %d run, %d failed\n", tests_run, tests_failed);
    return tests_failed ? 1 : 0;
}
