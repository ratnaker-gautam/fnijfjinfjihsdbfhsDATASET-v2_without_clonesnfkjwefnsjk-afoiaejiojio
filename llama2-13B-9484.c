//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 1000
#define MIN_NUMBER -1000

int main() {
    int num1, num2, sum, diff, mult, div, mod;
    char op;

    // Initialize variables
    num1 = (int)(rand() % MAX_NUMBER) + MIN_NUMBER;
    num2 = (int)(rand() % MAX_NUMBER) + MIN_NUMBER;
    sum = 0;
    diff = 0;
    mult = 0;
    div = 0;
    mod = 0;

    // Generate arithmetic operations randomly
    do {
        op = '+';
        if (rand() % 2) {
            op = '-';
        } else {
            op = '*';
        }
        if (rand() % 2) {
            op = '/';
        }
    } while (op == '+');

    // Perform arithmetic operations
    switch (op) {
        case '+':
            sum = num1 + num2;
            break;
        case '-':
            diff = num1 - num2;
            break;
        case '*':
            mult = num1 * num2;
            break;
        case '/':
            div = num1 / num2;
            break;
        case '%':
            mod = num1 % num2;
            break;
    }

    // Print results
    printf("Arithmetic Example:\n");
    printf("num1: %d, num2: %d, sum: %d, diff: %d, mult: %d, div: %d, mod: %d\n",
           num1, num2, sum, diff, mult, div, mod);

    return 0;
}