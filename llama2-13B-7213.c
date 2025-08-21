//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 1000
#define MIN_NUMBER -1000

int main() {
    int num1, num2, sum, diff, mult, div, mod;
    char operation[10];

    // Initialize variables
    num1 = -50;
    num2 = 125;
    sum = 0;
    diff = 0;
    mult = 0;
    div = 0;
    mod = 0;

    // Get operation from user
    printf("Enter an arithmetic operation (+, -, x, /, %): ");
    fgets(operation, 10, stdin);

    // Parse operation
    if (strcmp(operation, "+") == 0) {
        sum = num1 + num2;
    } else if (strcmp(operation, "-") == 0) {
        diff = num1 - num2;
    } else if (strcmp(operation, "*") == 0) {
        mult = num1 * num2;
    } else if (strcmp(operation, "/") == 0) {
        div = num1 / num2;
    } else if (strcmp(operation, "%") == 0) {
        mod = num1 % num2;
    }

    // Check for invalid inputs
    if (num1 < MIN_NUMBER || num2 < MIN_NUMBER || num1 > MAX_NUMBER || num2 > MAX_NUMBER) {
        printf("Invalid input. Please enter a valid number.\n");
        return 1;
    }

    // Print results
    printf("Result of %c %d and %d is:\n", operation, num1, num2);
    printf("Sum: %d\n", sum);
    printf("Difference: %d\n", diff);
    printf("Product: %d\n", mult);
    printf("Quotient: %d\n", div);
    printf("Remainder: %d\n", mod);

    return 0;
}