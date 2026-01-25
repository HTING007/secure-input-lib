#include <stdio.h>
#include "safeio.h"

int main(void) {
    int age = 0;
    char name[64];

    /* Read validated inputs using safeio (range-checked int, non-empty string). */
    int st = read_int("Enter your age (0-120): ", &age, 0, 120);
    if (st != SAFEIO_OK) {
        puts(st == SAFEIO_EOF ? "EOF received." : "Invalid age.");
        return 1;
    }

    st = read_string("Enter your name: ", name, sizeof(name));
    if (st != SAFEIO_OK) {
        puts(st == SAFEIO_EOF ? "EOF received." : "Invalid name.");
        return 1;
    }

    printf("Hello %s, age=%d\n", name, age);
    return 0;
}
