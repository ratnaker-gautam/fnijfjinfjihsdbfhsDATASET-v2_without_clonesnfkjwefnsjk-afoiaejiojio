//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: safe
#include <stdio.h>
#include <stdlib.h>

int main() {
    int num1, num2, choice;
    char operator;

    // Menu for arithmetic operations
    printf("Enter your choice:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square\n");
    printf("6. Cube\n");
    printf("7. Power\n");
    scanf("%d", &choice);

    // Input for two numbers
    printf("Enter two numbers:\n");
    scanf("%d%c%d", &num1, &operator, &num2);

    // Perform arithmetic operation based on user choice
    switch(choice) {
        case 1:
            // Addition
            printf("%.0f + %.0f = %.0f\n", num1, num2, num1 + num2);
            break;
        case 2:
            // Subtraction
            printf("%.0f - %.0f = %.0f\n", num1, num2, num1 - num2);
            break;
        case 3:
            // Multiplication
            printf("%.0f * %.0f = %.0f\n", num1, num2, num1 * num2);
            break;
        case 4:
            // Division
            if(num2 == 0)
                printf("Error! Division by zero is not allowed.\n");
            else
                printf("%.0f / %.0f = %.2f\n", num1, num2, (float)num1 / num2);
            break;
        case 5:
            // Square
            printf("Square of %.0f = %.0f\n", num1, num1 * num1);
            break;
        case 6:
            // Cube
            printf("Cube of %.0f = %.0f\n", num1, num1 * num1 * num1);
            break;
        case 7:
            // Power
            printf("%.0f raised to the power %.0f = %.0f\n", num1, num2, pow(num1, num2));
            break;
    }

    return 0;
}