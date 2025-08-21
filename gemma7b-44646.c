//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char operator;
    double operand1, operand2, result;

    printf("Enter an expression: ");

    // Get the expression from the user
    scanf("%s", buffer);

    // Parse the expression
    operator = buffer[0];
    operand1 = atof(buffer + 1);

    // Calculate the result
    switch (operator)
    {
        case '+':
            operand2 = atof(buffer + 3);
            result = operand1 + operand2;
            break;
        case '-':
            operand2 = atof(buffer + 3);
            result = operand1 - operand2;
            break;
        case '*':
            operand2 = atof(buffer + 3);
            result = operand1 * operand2;
            break;
        case '/':
            operand2 = atof(buffer + 3);
            result = operand1 / operand2;
            break;
        case '^':
            operand2 = atof(buffer + 3);
            result = pow(operand1, operand2);
            break;
        default:
            printf("Invalid operator.\n");
            return 1;
    }

    // Print the result
    printf("The result is: %.2lf\n", result);

    return 0;
}