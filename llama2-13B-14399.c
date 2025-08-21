//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    int num1, num2, sum;
    char op;

    // Initialize variables
    num1 = 13;
    num2 = 27;
    op = '+';

    // Generate a random operation
    srand(time(NULL));
    if (rand() % 2) {
        op = '*';
    } else {
        op = '/';
    }

    // Perform the operation
    switch (op) {
        case '+':
            sum = num1 + num2;
            break;
        case '-':
            sum = num1 - num2;
            break;
        case '*':
            sum = num1 * num2;
            break;
        case '/':
            sum = num1 / num2;
            break;
        default:
            sum = 0;
            break;
    }

    // Print the result
    printf("The result of %d %c %d is %d\n", num1, op, num2, sum);

    // Check if the result is magical
    if (sum == MAGIC_NUMBER) {
        printf("You got a magical result! The answer is %d\n", sum);
    } else {
        printf("Unfortunately, the result is not magical. The answer is %d\n", sum);
    }

    return 0;
}