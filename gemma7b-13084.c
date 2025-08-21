//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 255

void calculate(char **buffer, int *index, double *result)
{
    double num1, num2;
    char operator;

    num1 = atof(*buffer[*index - 1]) * 1.0;
    num2 = atof(*buffer[*index]) * 1.0;
    operator = buffer[*index - 1];

    switch (operator)
    {
        case '+':
            *result = num1 + num2;
            break;
        case '-':
            *result = num1 - num2;
            break;
        case '*':
            *result = num1 * num2;
            break;
        case '/':
            if (num2 == 0)
            {
                printf("Error: division by zero is not allowed.\n");
                return;
            }
            *result = num1 / num2;
            break;
    }

    *index++;
    *buffer = realloc(*buffer, MAX_BUFFER_SIZE * (*index + 1));
    buffer[*index] = '\0';
}

int main()
{
    char **buffer = NULL;
    int index = 0;
    double result = 0.0;

    buffer = malloc(MAX_BUFFER_SIZE);
    buffer[0] = '\0';

    printf("Enter an expression: ");

    // Read the expression from the user
    char ch;
    while ((ch = getchar()) != '\n')
    {
        if (index >= MAX_BUFFER_SIZE - 1)
        {
            printf("Error: buffer overflow.\n");
            return;
        }

        buffer[index++] = ch;
        buffer[index] = '\0';
    }

    // Calculate the result
    calculate(buffer, &index, &result);

    // Print the result
    if (result != 0.0)
    {
        printf("The result is: %.2lf\n", result);
    }

    free(buffer);

    return 0;
}