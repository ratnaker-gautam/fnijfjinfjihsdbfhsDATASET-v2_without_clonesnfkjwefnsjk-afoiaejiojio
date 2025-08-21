//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

void main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char operator;
    double operand1, operand2, result;
    int i = 0;

    // Loop until the user enters an operator or a newline character
    while (1)
    {
        // Get the next character from the user
        char ch = getchar();

        // Check if the character is an operator or a newline character
        if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^' || ch == '\n')
        {
            // Break out of the loop
            break;
        }

        // Append the character to the buffer
        buffer[i++] = ch;
    }

    // Extract the operator and operands from the buffer
    operator = buffer[0];
    operand1 = atof(buffer[1] - '0') * pow(10, buffer[2] - '0');
    operand2 = atof(buffer[3] - '0') * pow(10, buffer[4] - '0');

    // Perform the calculation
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
    }

    // Display the result
    printf("%lf", result);
    printf("\n");
}