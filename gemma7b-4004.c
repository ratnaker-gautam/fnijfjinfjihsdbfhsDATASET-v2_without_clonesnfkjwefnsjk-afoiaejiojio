//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void validateInput(char *);

int main()
{
    char inputBuffer[MAX_BUFFER_SIZE];
    char operator;
    double operand1, operand2, result;

    printf("Enter an expression: ");

    // Get the user input
    fgets(inputBuffer, MAX_BUFFER_SIZE, stdin);

    // Validate the input
    validateInput(inputBuffer);

    // Parse the input expression
    operator = inputBuffer[0];
    operand1 = atof(inputBuffer + 1);

    // Calculate the result
    switch (operator)
    {
        case '+':
            operand2 = atof(inputBuffer + 2);
            result = operand1 + operand2;
            break;
        case '-':
            operand2 = atof(inputBuffer + 2);
            result = operand1 - operand2;
            break;
        case '*':
            operand2 = atof(inputBuffer + 2);
            result = operand1 * operand2;
            break;
        case '/':
            operand2 = atof(inputBuffer + 2);
            if (operand2 == 0)
            {
                printf("Cannot divide by zero\n");
                return 1;
            }
            result = operand1 / operand2;
            break;
        default:
            printf("Invalid operator\n");
            return 1;
    }

    // Display the result
    printf("The result is: %.2lf\n", result);

    return 0;
}

void validateInput(char *input)
{
    // Check for invalid characters
    if (strpbrk(input, "+-*/%^") != NULL)
    {
        printf("Invalid input: contains non-numeric characters\n");
        exit(1);
    }

    // Check for missing operators
    if (strlen(input) < 3)
    {
        printf("Invalid input: missing operator\n");
        exit(1);
    }

    // Check for invalid operators
    if (input[0] != '+' && input[0] != '-' && input[0] != '*' && input[0] != '/')
    {
        printf("Invalid input: invalid operator\n");
        exit(1);
    }
}