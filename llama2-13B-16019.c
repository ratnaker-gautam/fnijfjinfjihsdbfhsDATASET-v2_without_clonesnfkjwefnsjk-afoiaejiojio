//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_NUMBER 42

int main() {
    int num1, num2, result;
    char op;

    // Generate a random number between 1 and 10
    num1 = (int)(rand() % 10) + 1;

    // Ask the user for an operation
    printf("Enter an operation (+, -, *, /, or ^): ");
    scanf("%c", &op);

    // Generate a random number between 1 and 10
    num2 = (int)(rand() % 10) + 1;

    // Perform the operation
    switch (op) {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            result = num1 / num2;
            break;
        case '^':
            result = pow(num1, num2);
            break;
        default:
            result = -1;
            break;
    }

    // Print the result
    printf("Result: %d\n", result);

    // Check if the result is equal to MAGIC_NUMBER
    if (result == MAGIC_NUMBER) {
        printf("Congratulations, you have found the secret number!\n");
    } else {
        printf("Better luck next time...\n");
    }

    return 0;
}