//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char operator;
    double num1, num2, result;

    printf("Welcome to the Scientific Calculator!\n");
    printf("Please enter your expression: ");

    // Get the user's input
    scanf("%s", buffer);

    // Parse the user's input
    operator = buffer[0];
    num1 = atof(buffer + 1);
    num2 = atof(buffer + 3);

    // Perform the calculation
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
            result = num1 / num2;
            break;
        case '^':
            result = pow(num1, num2);
            break;
        default:
            printf("Invalid operator.\n");
            return 1;
    }

    // Display the result
    printf("The result is: %.2lf\n", result);

    return 0;
}