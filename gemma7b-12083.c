//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

void main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0, num1 = 0, num2 = 0, operator = 0;

    printf("Welcome to the Scientific Calculator!\n");

    // Get the user input
    printf("Enter an expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the input
    for (i = 0; buffer[i] != '\0'; i++)
    {
        // Check if the character is a number
        if (buffer[i] >= '0' && buffer[i] <= '9')
        {
            // Convert the character to an integer
            num1 = num1 * 10 + buffer[i] - '0';
        }
        // Check if the character is an operator
        else if (buffer[i] == '+' || buffer[i] == '-' || buffer[i] == '*' || buffer[i] == '/')
        {
            // Store the operator
            operator = buffer[i];
            // Convert the first number to an integer
            num2 = num1;
            // Reset num1 to 0
            num1 = 0;
        }
    }

    // Check if the input is valid
    if (num1 == 0 && operator == 0)
    {
        printf("Error: Invalid input.\n");
    }
    else
    {
        // Perform the calculation
        switch (operator)
        {
            case '+':
                num1 = num2 + num1;
                break;
            case '-':
                num1 = num2 - num1;
                break;
            case '*':
                num1 = num2 * num1;
                break;
            case '/':
                if (num2 == 0)
                {
                    printf("Error: Division by zero is not allowed.\n");
                }
                else
                {
                    num1 = num2 / num1;
                }
                break;
            default:
                printf("Error: Invalid operator.\n");
                break;
        }

        // Print the result
        printf("The result is: %d\n", num1);
    }

    return 0;
}