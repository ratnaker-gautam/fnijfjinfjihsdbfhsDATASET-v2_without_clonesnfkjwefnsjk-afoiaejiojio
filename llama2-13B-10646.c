//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    srand(time(NULL));

    int num1, num2, sum, diff, mult, div;
    char op;

    printf("Welcome to the random math exercise! \n");

    // Generate two random numbers
    num1 = rand() % 100;
    num2 = rand() % 100;

    // Generate a random operation
    op = '+';
    if (rand() % 2) {
        op = '-';
    } else {
        op = '*';
    }

    // Perform the operation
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
        default:
            printf("Error: invalid operation %c\n", op);
            return 1;
    }

    // Print the result
    printf("Result: %d\n", sum);

    // Check if the result is equal to MAGIC_NUMBER
    if (sum == MAGIC_NUMBER) {
        printf("Congratulations! You got the magic number %d\n", MAGIC_NUMBER);
    } else {
        printf("Bummer! The result was not the magic number %d\n", MAGIC_NUMBER);
    }

    return 0;
}