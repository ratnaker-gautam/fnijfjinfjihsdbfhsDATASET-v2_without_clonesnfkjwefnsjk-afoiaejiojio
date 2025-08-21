//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: safe
/*
 * C Scientific Calculator Implementation Example Program
 *
 * This program implements a simple scientific calculator that can perform
 * basic mathematical operations on numbers.
 *
 * Author: [Your Name]
 * Date:   [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the functions
void calculate(int num1, char op, int num2) {
    switch (op) {
        case '+':
            printf("%d + %d = %d\n", num1, num2, num1 + num2);
            break;
        case '-':
            printf("%d - %d = %d\n", num1, num2, num1 - num2);
            break;
        case '*':
            printf("%d * %d = %d\n", num1, num2, num1 * num2);
            break;
        case '/':
            if (num2 == 0) {
                printf("Division by zero is not allowed.\n");
            } else {
                printf("%d / %d = %d\n", num1, num2, num1 / num2);
            }
            break;
        case '^':
            printf("%d ^ %d = %d\n", num1, num2, pow(num1, num2));
            break;
        default:
            printf("Invalid operation.\n");
            break;
    }
}

// Define the main function
int main() {
    int num1, num2;
    char op;

    printf("Enter the first number: ");
    scanf("%d", &num1);

    printf("Enter the operation (+, -, *, /, ^): ");
    scanf(" %c", &op);

    printf("Enter the second number: ");
    scanf("%d", &num2);

    calculate(num1, op, num2);

    return 0;
}