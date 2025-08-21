//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    double result = 0.0;
    double operand1 = 0.0;
    double operand2 = 0.0;
    char operator = '\0';

    printf("Enter an expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the expression
    operand1 = atof(buffer);
    operator = buffer[strlen(buffer) - 1];
    operand2 = atof(buffer + strlen(buffer) - 1);

    // Calculate the result
    switch (operator)
    {
        case '+':
            result = operand1 + operand2;
            break;
        case '-':
            result = operand1 - operand2;
            break;
        case '*':
            result = operand1 * operand2;
            break;
        case '/':
            result = operand1 / operand2;
            break;
        case '^':
            result = pow(operand1, operand2);
            break;
        default:
            printf("Invalid operator.\n");
            exit(1);
    }

    // Display the result
    printf("The result is: %.2lf\n", result);

    return 0;
}