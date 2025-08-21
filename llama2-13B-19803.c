//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_OPERATIONS 10
#define MAX_NUMBERS 10

typedef struct {
    int num;
    char op;
} operation;

operation operations[MAX_OPERATIONS] = {
    {1, '+'},
    {2, '-'},
    {3, '*'},
    {4, '/'},
    {5, '^'},
    {6, '&'},
    {7, '|'},
    {8, '~'},
    {9, '('},
    {10, ')'}};

int main() {
    int num1, num2, result;
    char op;

    // Initialize the universe
    srand(time(NULL));
    printf("Welcome to the Cosmic Calculator!\n");

    // Get the first number from the user
    printf("Enter the first number: ");
    scanf("%d", &num1);

    // Get the second number from the user
    printf("Enter the second number: ");
    scanf("%d", &num2);

    // Get the operation from the user
    printf("Enter the operation (+, -, *, /, ^, &, |, ~, (, or )): ");
    scanf(" %c", &op);

    // Perform the arithmetic operation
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
        case '&':
            result = num1 & num2;
            break;
        case '|':
            result = num1 | num2;
            break;
        case '~':
            result = ~num1;
            break;
        case '(':
            result = num1 + num2;
            break;
        case ')':
            result = num1 - num2;
            break;
        default:
            printf("Invalid operation. Please try again.\n");
            return 1;
    }

    // Print the result
    printf("Result: %d\n", result);

    // Get the next operation from the user
    printf("Enter the next operation (+, -, *, /, ^, &, |, ~, (, or )): ");

    return 0;
}