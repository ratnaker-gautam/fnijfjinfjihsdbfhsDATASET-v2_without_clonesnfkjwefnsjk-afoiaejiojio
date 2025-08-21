//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

void main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0, number_of_operators = 0, operator_position = -1, is_operator_valid = 0, result = 0;
    char operator;

    printf("Enter an expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Loop over the input buffer to identify operators and numbers
    for (i = 0; buffer[i] != '\0'; i++)
    {
        // Check if the character is an operator
        if (buffer[i] >= 'a' && buffer[i] <= 'z')
        {
            // Increment the number of operators
            number_of_operators++;

            // Record the position of the operator
            operator_position = i;

            // Validate the operator
            is_operator_valid = 1;
        }
        // Check if the character is a number
        else if (buffer[i] >= '0' && buffer[i] <= '9')
        {
            // Convert the character to an integer
            int number = buffer[i] - '0';

            // Add the number to the result
            result += number * pow(10, number_of_operators);
        }
    }

    // Check if the expression is valid
    if (is_operator_valid == 0)
    {
        printf("Invalid expression.\n");
    }
    // Calculate the result of the expression
    else
    {
        printf("The result of the expression is: %d\n", result);
    }

    return 0;
}