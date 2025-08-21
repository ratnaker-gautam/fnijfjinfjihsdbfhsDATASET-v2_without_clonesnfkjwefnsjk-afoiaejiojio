//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i, j, n, flag = 0, result = 0;
    char operator;

    printf("Enter an expression: ");

    // Get the expression from the user
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the expression
    n = 0;
    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (buffer[i] >= 'a' && buffer[i] <= 'z')
        {
            flag = 1;
            operator = buffer[i];
            break;
        }
        n++;
    }

    // Calculate the result
    if (flag)
    {
        int num1 = atoi(&buffer[0]);
        int num2 = atoi(&buffer[n + 1]);

        switch (operator)
        {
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
                if (num2 == 0)
                {
                    printf("Error: division by zero is not allowed.\n");
                }
                else
                {
                    result = num1 / num2;
                }
                break;
            default:
                printf("Error: invalid operator.\n");
                break;
        }

        // Print the result
        printf("The result is: %d\n", result);
    }
    else
    {
        printf("Error: invalid expression.\n");
    }

    return 0;
}