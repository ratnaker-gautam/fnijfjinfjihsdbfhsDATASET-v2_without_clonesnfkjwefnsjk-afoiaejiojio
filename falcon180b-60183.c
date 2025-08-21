//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <limits.h>

int main() {
    int num1, num2, result;
    char operator;

    // Initializing random seed
    srand(time(NULL));

    // Generating random operator
    operator = rand() % 4 + 1;

    // Generating random numbers within the range of 1 to 100
    num1 = rand() % 100 + 1;
    num2 = rand() % 100 + 1;

    // Displaying the numbers and operator to the user
    printf("Random numbers generated:\n");
    printf("Number 1: %d\n", num1);
    printf("Number 2: %d\n", num2);
    printf("Operator: %c\n", operator);

    // Performing arithmetic operation based on the generated operator
    switch (operator) {
        case 1: // Addition
            result = num1 + num2;
            break;
        case 2: // Subtraction
            result = num1 - num2;
            break;
        case 3: // Multiplication
            result = num1 * num2;
            break;
        case 4: // Division
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
                exit(1);
            }
            result = num1 / num2;
            break;
        default:
            printf("Error: Invalid operator.\n");
            exit(1);
    }

    // Displaying the result to the user
    printf("Result: %d\n", result);

    return 0;
}