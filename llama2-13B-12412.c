//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MIN_VALUE 100
#define MAX_VALUE 1000
#define STEP 50

int main() {
    int i, j, k, l;
    float sum = 0;
    char operation;

    printf("Welcome to the Automated Arithmetic Program!\n");

    // Generate random numbers
    for (i = MIN_VALUE; i <= MAX_VALUE; i += STEP) {
        for (j = MIN_VALUE; j <= MAX_VALUE; j += STEP) {
            for (k = MIN_VALUE; k <= MAX_VALUE; k += STEP) {
                for (l = MIN_VALUE; l <= MAX_VALUE; l += STEP) {
                    // Perform arithmetic operations
                    if (i > j) {
                        operation = '+';
                    } else if (i < j) {
                        operation = '-';
                    } else {
                        operation = '*';
                    }
                    sum += (float)i * (float)j;
                    if (k != 0) {
                        sum += (float)k * (float)l;
                    }
                    printf("%c %d %d = %f\n", operation, i, j, k, l, sum);
                }
            }
        }
    }

    // Generate random decimal numbers
    for (i = MIN_VALUE; i <= MAX_VALUE; i += STEP) {
        for (j = MIN_VALUE; j <= MAX_VALUE; j += STEP) {
            for (k = MIN_VALUE; k <= MAX_VALUE; k += STEP) {
                for (l = MIN_VALUE; l <= MAX_VALUE; l += STEP) {
                    // Perform arithmetic operations
                    if (i > j) {
                        operation = '+';
                    } else if (i < j) {
                        operation = '-';
                    } else {
                        operation = '*';
                    }
                    sum += (float)i * (float)j;
                    if (k != 0) {
                        sum += (float)k * (float)l;
                    }
                    printf("%c %f %f = %f\n", operation, i, j, k, l, sum);
                }
            }
        }
    }

    // Generate random hexadecimal numbers
    for (i = MIN_VALUE; i <= MAX_VALUE; i += STEP) {
        for (j = MIN_VALUE; j <= MAX_VALUE; j += STEP) {
            for (k = MIN_VALUE; k <= MAX_VALUE; k += STEP) {
                for (l = MIN_VALUE; l <= MAX_VALUE; l += STEP) {
                    // Perform arithmetic operations
                    if (i > j) {
                        operation = '+';
                    } else if (i < j) {
                        operation = '-';
                    } else {
                        operation = '*';
                    }
                    sum += (float)i * (float)j;
                    if (k != 0) {
                        sum += (float)k * (float)l;
                    }
                    printf("%c %x %x = %x\n", operation, i, j, k, l, sum);
                }
            }
        }
    }

    return 0;
}