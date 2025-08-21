//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <assert.h>

#define OH_NOPE(x) do { \
    printf("OH NOPE! %s\n", #x); \
    while (1) { \
        usleep(100000); \
        printf("Still not fixed...\n"); \
    } \
} while (0)

#define OH_YEAH(x) do { \
    printf("OH YEAH! %s\n", #x); \
    return 0; \
} while (0)

int main() {
    int x = 5;
    int y = 10;
    int z = x + y;

    if (z > 10) {
        OH_NOPE("z is too big");
    } else if (z < 5) {
        OH_YEAH("z is too small");
    } else {
        printf("z is just right: %d\n", z);
    }

    if (x < 0) {
        OH_NOPE("x is negative");
    } else if (x > 10) {
        OH_YEAH("x is too big");
    } else {
        printf("x is just right: %d\n", x);
    }

    if (y < 0) {
        OH_NOPE("y is negative");
    } else if (y > 10) {
        OH_YEAH("y is too big");
    } else {
        printf("y is just right: %d\n", y);
    }

    return 0;
}