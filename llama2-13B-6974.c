//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

int main() {
    int num1, num2, result;
    char operation;
    char input[MAX_LENGTH];

    // Initialize variables
    num1 = 5;
    num2 = 10;
    result = 0;

    // Get operation from user
    printf("Enter an arithmetic operation (+, -, *, /, or %c): ", '*');
    fgets(input, MAX_LENGTH, stdin);
    operation = input[0];

    // Perform operation
    if (operation == '+') {
        result = num1 + num2;
    } else if (operation == '-') {
        result = num1 - num2;
    } else if (operation == '*') {
        result = num1 * num2;
    } else if (operation == '/') {
        result = num1 / num2;
    } else {
        result = num1 % num2;
    }

    // Print result
    printf("Result: %d\n", result);

    // Get another operation from user
    printf("Enter another arithmetic operation (+, -, *, /, or %c): ", '*');
    fgets(input, MAX_LENGTH, stdin);
    operation = input[0];

    // Perform another operation
    if (operation == '+') {
        result = result + num1;
    } else if (operation == '-') {
        result = result - num1;
    } else if (operation == '*') {
        result = result * num1;
    } else if (operation == '/') {
        result = result / num1;
    } else {
        result = result % num1;
    }

    // Print final result
    printf("Final result: %d\n", result);

    return 0;
}