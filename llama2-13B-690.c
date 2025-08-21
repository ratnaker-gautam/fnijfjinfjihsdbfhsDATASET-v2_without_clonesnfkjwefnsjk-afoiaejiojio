//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    int num1, num2, sum, product, difference, quotient, remainder;
    char operation[10];

    printf("Welcome to the Arithmetic Adventure! \n");

    // Initialize variables
    num1 = 10;
    num2 = 20;
    sum = 0;
    product = 0;
    difference = 0;
    quotient = 0;
    remainder = 0;

    // Get operation from user
    printf("Enter an operation (+, -, x, /): ");
    fgets(operation, 10, stdin);

    // Perform operation
    if (strcmp(operation, "+") == 0) {
        sum = num1 + num2;
    } else if (strcmp(operation, "-") == 0) {
        difference = num1 - num2;
    } else if (strcmp(operation, "*") == 0) {
        product = num1 * num2;
    } else if (strcmp(operation, "/") == 0) {
        quotient = num1 / num2;
        remainder = num1 % num2;
    }

    // Print results
    printf("Result of %d %s %d: %d\n", num1, operation, num2, sum);
    printf("Result of %d %s %d: %d\n", num1, operation, num2, product);
    printf("Result of %d %s %d: %d\n", num1, operation, num2, difference);
    printf("Result of %d %s %d: %d\n", num1, operation, num2, quotient);
    printf("Result of %d %s %d: %d\n", num1, operation, num2, remainder);

    // Add some magic
    if (sum == MAGIC_NUMBER) {
        printf("Congratulations, you found the secret number! \n");
    }

    return 0;
}