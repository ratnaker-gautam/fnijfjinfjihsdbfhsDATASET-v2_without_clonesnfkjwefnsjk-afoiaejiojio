//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

/*
 * This program is an introspective style C arithmetic example.
 * It demonstrates the use of various arithmetic operations in C.
 */

int main() {
    int num1, num2, result;
    double num3, num4, result_double;
    char choice;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate random numbers for the arithmetic operations
    num1 = rand() % 100;
    num2 = rand() % 100;
    num3 = rand() / (double)RAND_MAX;
    num4 = rand() / (double)RAND_MAX;

    // Prompt the user to choose an arithmetic operation
    printf("Enter the arithmetic operation you want to perform:\n");
    printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Remainder\n6. Power\n");
    scanf("%c", &choice);

    switch (choice) {
        case '1':
            // Addition
            result = num1 + num2;
            printf("Result: %d\n", result);
            break;
        case '2':
            // Subtraction
            result = num1 - num2;
            printf("Result: %d\n", result);
            break;
        case '3':
            // Multiplication
            result = num1 * num2;
            printf("Result: %d\n", result);
            break;
        case '4':
            // Division
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
            } else {
                result = num1 / num2;
                printf("Result: %d\n", result);
            }
            break;
        case '5':
            // Remainder
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
            } else {
                result = num1 % num2;
                printf("Result: %d\n", result);
            }
            break;
        case '6':
            // Power
            result_double = pow(num3, num4);
            printf("Result: %.2f\n", result_double);
            break;
        default:
            printf("Error: Invalid arithmetic operation.\n");
    }

    return 0;
}