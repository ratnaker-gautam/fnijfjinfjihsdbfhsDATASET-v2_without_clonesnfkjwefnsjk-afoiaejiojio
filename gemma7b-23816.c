//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    char operator;
    double number1, number2;
    double result;

    printf("Welcome to the Crazy Calculator!\n");

    // Loop to get the input from the user
    while (1)
    {
        // Get the input from the user
        printf("Enter an expression: ");
        fgets(buffer, MAX_BUFFER_SIZE, stdin);

        // Check if the input is valid
        if (buffer[0] == '\0')
        {
            printf("Error: invalid input.\n");
            continue;
        }

        // Parse the input
        i = 0;
        operator = '\0';
        number1 = 0;
        number2 = 0;

        // Loop over the input to find the operator and numbers
        while (buffer[i] != '\0')
        {
            // Check if the character is an operator
            if (buffer[i] == '+' || buffer[i] == '-' || buffer[i] == '*' || buffer[i] == '/')
            {
                operator = buffer[i];
            }
            // Check if the character is a number
            else if (buffer[i] >= '0' && buffer[i] <= '9')
            {
                number1 = number1 * 10 + buffer[i] - '0';
            }
            i++;
        }

        // Check if the operator is valid
        if (operator == '\0')
        {
            printf("Error: invalid operator.\n");
            continue;
        }

        // Calculate the result
        switch (operator)
        {
            case '+':
                number2 = number1 + number2;
                break;
            case '-':
                number2 = number1 - number2;
                break;
            case '*':
                number2 = number1 * number2;
                break;
            case '/':
                if (number2 == 0)
                {
                    printf("Error: division by zero is not allowed.\n");
                    continue;
                }
                number2 = number1 / number2;
                break;
            default:
                printf("Error: invalid operator.\n");
                continue;
        }

        // Print the result
        printf("The result is: %.2lf\n", number2);

        // Break out of the loop
        break;
    }

    return 0;
}