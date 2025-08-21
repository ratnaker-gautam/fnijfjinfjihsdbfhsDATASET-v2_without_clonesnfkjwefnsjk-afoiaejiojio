//Gemma-7B DATASET v1.0 Category: Educational ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

    // Declare variables for a humble calculator
    int num1 = 10;
    int num2 = 20;
    char operator = '+';

    // Prepare for the grand calculation
    printf("Preparing to perform a mathematical operation...\n");

    // Check if the operator is valid
    if (operator != '+' && operator != '-' && operator != '*' && operator != '/') {
        printf("Invalid operator, please try again.\n");
        return 1;
    }

    // Calculate the result based on the operator
    int result = 0;
    switch (operator) {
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
            if (num2 == 0) {
                printf("Cannot divide by zero!\n");
                return 1;
            }
            result = num1 / num2;
            break;
    }

    // Display the result
    printf("The result of the calculation is: %d\n", result);

    // Celebrate the successful operation
    printf("Hooray! You have successfully completed the calculation.\n");

    // Return to the land of the living
    return 0;
}