//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Scientific Calculator function
void sci_calc()
{
    // Declare variables
    double num1, num2, result;
    char operator;

    // Get the first number from the user
    printf("Enter the first number: ");
    scanf("%lf", &num1);

    // Get the operator from the user
    printf("Enter the operator (+, -, *, /, ^, %): ");
    scanf(" %c", &operator);

    // Get the second number from the user
    printf("Enter the second number: ");
    scanf("%lf", &num2);

    // Perform the calculation based on the operator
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
        case '%':
            result = fmod(num1, num2);
            break;
        default:
            printf("Invalid operator.\n");
            return;
    }

    // Display the result
    printf("The result is: %lf\n", result);
}

int main()
{
    // Call the Scientific Calculator function
    sci_calc();

    return 0;
}