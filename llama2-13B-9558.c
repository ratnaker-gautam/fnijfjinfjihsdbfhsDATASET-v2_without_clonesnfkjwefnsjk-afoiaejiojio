//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAGIC_NUMBER 42

int main() {
    int num1, num2, sum, product, square, cube;
    char operation[10];

    printf("Welcome to the Arithmetic Playground! \n");

    // Initialize variables
    num1 = 5;
    num2 = 10;
    sum = 0;
    product = 1;
    square = 0;
    cube = 0;

    // Get operation from user
    printf("Enter an operation (+, -, *, /): ");
    fgets(operation, 10, stdin);

    // Perform operation
    if (strcmp(operation, "+") == 0) {
        sum = num1 + num2;
    } else if (strcmp(operation, "-") == 0) {
        sum = num1 - num2;
    } else if (strcmp(operation, "*") == 0) {
        product = num1 * num2;
    } else if (strcmp(operation, "/") == 0) {
        if (num2 == 0) {
            printf("Error: cannot divide by zero!");
            return 1;
        }
        sum = num1 / num2;
    } else {
        printf("Invalid operation. Please try again.");
        return 1;
    }

    // Print results
    printf("Result of %d %s %d: %d\n", num1, operation, num2, sum);

    // Magic numbers
    if (sum == MAGIC_NUMBER) {
        printf("Congratulations! You found the magic number %d!", MAGIC_NUMBER);
    }

    // Square and cube
    square = num1 * num1;
    cube = num1 * num1 * num1;

    // Print square and cube
    printf("Square of %d: %d\n", num1, square);
    printf("Cube of %d: %d\n", num1, cube);

    return 0;
}