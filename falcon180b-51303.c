//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Define the number of cases
#define NUM_CASES 5

// Define the function prototypes
int calculate(int a, int b, char operation);
void print_result(int result);

int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Loop through each case
    for (int i = 0; i < NUM_CASES; i++) {
        // Generate random numbers and an operation
        int num1 = rand() % 100;
        int num2 = rand() % 100;
        char operation = 'A' + rand() % 4;

        // Calculate the result
        int result = calculate(num1, num2, operation);

        // Print the result
        printf("Case %d:\n", i + 1);
        printf("Numbers: %d and %d\n", num1, num2);
        printf("Operation: %c\n", operation);
        printf("Result: %d\n", result);
        printf("\n");
    }

    return 0;
}

// Calculate the result of the operation
int calculate(int a, int b, char operation) {
    switch (operation) {
        case 'A': // Addition
            return a + b;
        case 'S': // Subtraction
            return a - b;
        case 'M': // Multiplication
            return a * b;
        case 'D': // Division
            if (b == 0) {
                printf("Error: Division by zero is not allowed.\n");
                exit(1);
            }
            return a / b;
        default:
            printf("Error: Invalid operation.\n");
            exit(1);
    }
}

// Print the result
void print_result(int result) {
    if (result == 0) {
        printf("The result is zero.\n");
    } else if (result > 0) {
        printf("The result is positive.\n");
    } else {
        printf("The result is negative.\n");
    }
}