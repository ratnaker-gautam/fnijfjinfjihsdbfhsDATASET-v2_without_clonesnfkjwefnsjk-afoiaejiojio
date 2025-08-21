//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_LENGTH 1024

void divide_by_zero(int x, int y) {
    if (y == 0) {
        fprintf(stderr, "Division by zero! x = %d, y = %d\n", x, y);
        abort();
    }
}

int main() {
    int x, y;
    char *message;

    // Test 1: Zero divisor
    x = 10;
    y = 0;
    divide_by_zero(x, y);

    // Test 2: Negative divisor
    x = -10;
    y = 5;
    divide_by_zero(x, y);

    // Test 3: Large divisor
    x = 1000;
    y = 5;
    divide_by_zero(x, y);

    // Test 4: Small divisor
    x = 5;
    y = 1;
    divide_by_zero(x, y);

    // Test 5: Non-integer divisor
    x = 3.14;
    y = 2.71;
    divide_by_zero(x, y);

    // Test 6: Infinite loop
    while (1) {
        continue;
    }

    // Test 7: NULL pointer
    message = NULL;
    divide_by_zero(x, message);

    return 0;
}