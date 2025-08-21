//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    int num1, num2, sum;
    char op;

    // Generate a random number between 1 and 10
    num1 = (int)(rand() % 10) + 1;

    // Generate a random operator (add, subtract, multiply, or divide)
    op = '+';
    if (num1 < 5) {
        op = '-';
    } else if (num1 < 9) {
        op = '*';
    } else {
        op = '/';
    }

    // Generate a second random number between 1 and 10
    num2 = (int)(rand() % 10) + 1;

    // Perform the operation
    sum = 0;
    if (op == '+') {
        sum = num1 + num2;
    } else if (op == '-') {
        sum = num1 - num2;
    } else if (op == '*') {
        sum = num1 * num2;
    } else {
        sum = num1 / num2;
    }

    // Print the result
    printf("The result of %d %c %d is %d\n", num1, op, num2, sum);

    // Check if the result is equal to MAGIC_NUMBER
    if (sum == MAGIC_NUMBER) {
        printf("Congratulations! You have found the magic number %d\n", MAGIC_NUMBER);
    } else {
        printf("Too bad, the magic number was not found\n");
    }

    return 0;
}