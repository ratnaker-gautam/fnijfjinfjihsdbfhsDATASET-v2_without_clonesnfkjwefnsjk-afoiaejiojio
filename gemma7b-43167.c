//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

void paranoid_calculator()
{
    char buffer[256];
    char *token;
    int i = 0;
    int num1 = 0;
    int num2 = 0;
    int operator = 0;

    system("/bin/rm -rf tmp"); // Delete temporary directory
    system("/bin/mkdir tmp"); // Create temporary directory

    printf("Enter an expression: ");
    fgets(buffer, 256, stdin);

    token = strtok(buffer, " "); // Tokenize the expression

    while (token)
    {
        if (isdigit(token[0])) // Check if token is a number
        {
            num1 = atoi(token); // Convert token to integer
            i++;
        }
        else if (operator == 0) // Check if operator has already been used
        {
            operator = 1;
            num2 = atoi(token); // Convert token to integer
            i++;
        }
        else
        {
            printf("Error: invalid expression.\n");
            exit(1);
        }

        token = strtok(NULL, " "); // Get next token
    }

    if (i < 2) // Check if there are enough operands
    {
        printf("Error: invalid expression.\n");
        exit(1);
    }

    switch (operator)
    {
        case 1:
            printf("The result is: %d\n", num1 + num2);
            break;
        case 2:
            printf("The result is: %d\n", num1 - num2);
            break;
        case 3:
            printf("The result is: %d\n", num1 * num2);
            break;
        case 4:
            if (num2 == 0)
            {
                printf("Error: division by zero.\n");
                exit(1);
            }
            printf("The result is: %d\n", num1 / num2);
            break;
        default:
            printf("Error: invalid operator.\n");
            exit(1);
    }

    system("/bin/rm -rf tmp"); // Delete temporary directory
}

int main()
{
    paranoid_calculator();

    return 0;
}