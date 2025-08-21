//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 256

void scientific_calculator(void)
{
    char buffer[MAX_BUFFER_SIZE];
    double number, result, exponent;
    int i, sign = 1, operation = 0;

    printf("Enter an expression: ");

    // Get the expression from the user
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the expression
    i = 0;
    number = 0;
    exponent = 0;
    sign = 1;
    operation = 0;

    while (buffer[i] != '\0')
    {
        // Check for numbers
        if (buffer[i] >= '0' && buffer[i] <= '9')
        {
            number = number * 10 + buffer[i] - '0';
        }
        // Check for exponents
        else if (buffer[i] == 'e' || buffer[i] == 'E')
        {
            exponent = exponent * 10 + buffer[i] - '0';
        }
        // Check for operators
        else if (buffer[i] == '+' || buffer[i] == '-' || buffer[i] == '*' || buffer[i] == '/')
        {
            operation = buffer[i];
            sign = 1;
        }
        // Check for parentheses
        else if (buffer[i] == '(' || buffer[i] == ')')
        {
            // Parentheses are ignored for this calculator
        }

        i++;
    }

    // Calculate the result
    switch (operation)
    {
        case '+':
            result = number + sign * exponent;
            break;
        case '-':
            result = number - sign * exponent;
            break;
        case '*':
            result = number * sign * exponent;
            break;
        case '/':
            result = number / sign * exponent;
            break;
    }

    // Display the result
    printf("The result is: %.10lf\n", result);
}

int main(void)
{
    scientific_calculator();

    return 0;
}