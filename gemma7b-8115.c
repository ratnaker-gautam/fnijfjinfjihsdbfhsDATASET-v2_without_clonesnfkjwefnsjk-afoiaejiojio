//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    long int result = 0;
    long int num1 = 0;
    long int num2 = 0;
    char operator = '\0';

    memset(buffer, '\0', MAX_BUFFER_SIZE);

    printf("Enter an expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Paranoid validation
    if (strcmp(buffer, " ") == 0)
    {
        printf("Error: Invalid input.\n");
        exit(1);
    }

    // Convert the expression into an array of tokens
    char *token = strtok(buffer, " ");

    // Iterate over the tokens
    while (token)
    {
        // Check if the token is an operator
        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0 || strcmp(token, "/") == 0)
        {
            operator = *token;
        }
        // Check if the token is a number
        else if (isdigit(token[0]))
        {
            num1 = atoi(token);
            num2 = num1;
        }
        // Increment the token pointer
        token = strtok(NULL, " ");
    }

    // Check if the operator is valid
    if (operator == '\0')
    {
        printf("Error: Invalid operator.\n");
        exit(1);
    }

    // Calculate the result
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
                printf("Error: Division by zero.\n");
                exit(1);
            }
            result = num1 / num2;
            break;
    }

    // Print the result
    printf("The result is: %ld\n", result);

    return 0;
}