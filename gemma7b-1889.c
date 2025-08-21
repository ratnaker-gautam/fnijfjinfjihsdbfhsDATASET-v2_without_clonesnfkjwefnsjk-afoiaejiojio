//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main()
{
    int num1, num2, choice, result;
    float fnum1, fnum2, fresult;
    char operator;

    // Display a futuristic calculator interface
    printf("\n-----------------------------------------------------\n");
    printf("           __Futuristic Calculator__           \n");
    printf("-----------------------------------------------------\n");

    // Get the operator's choice
    printf("Enter an operator (+, -, *, /, %): ");
    scanf(" %c", &operator);

    // Get the first number
    printf("Enter the first number: ");
    scanf(" %d", &num1);

    // Get the second number
    printf("Enter the second number: ");
    scanf(" %d", &num2);

    // Perform the operation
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
        case '%':
            result = num1 % num2;
            break;
    }

    // Display the result
    printf("The result is: %d\n", result);

    // Display a futuristic ending message
    printf("\n-----------------------------------------------------\n");
    printf("           _Thank you for using the Future Calculator_           \n");
    printf("-----------------------------------------------------\n");

    return 0;
}