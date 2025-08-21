//Falcon2-11B DATASET v1.0 Category: Syntax parsing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a function to recursively parse an arithmetic expression
int parse_expression(char *expr, int *result, int *error) {
    // Base case: if the expression is empty, return 0
    if (strlen(expr) == 0) {
        return 0;
    }

    // Check if the first character is an operator
    char op = expr[0];
    if (op == '+' || op == '-' || op == '*' || op == '/') {
        // Get the next two characters
        char num1[100];
        char num2[100];
        strncpy(num1, &expr[1], 99);
        strncpy(num2, &expr[3], 99);

        // Parse the first number
        int num1_val = parse_expression(num1, &result[0], error);

        // Parse the second number
        int num2_val = parse_expression(num2, &result[1], error);

        // Perform the operation and update the result
        if (op == '+') {
            result[0] += result[1];
        } else if (op == '-') {
            result[0] -= result[1];
        } else if (op == '*') {
            result[0] *= result[1];
        } else if (op == '/') {
            result[0] /= result[1];
        }

        // Check if the operation was successful
        if (*error == 0) {
            return 1;
        } else {
            return 0;
        }
    } else {
        // The first character must be a number
        char num[100];
        strncpy(num, &expr[1], 99);

        // Parse the number
        int num_val = strtol(num, NULL, 10);

        // Update the result
        result[0] = num_val;

        // Check if the parsing was successful
        if (*error == 0) {
            return 1;
        } else {
            return 0;
        }
    }
}

// Define a function to print the result of an expression
void print_result(int result[2]) {
    printf("%d\n", result[0]);
}

int main() {
    // Define an expression to parse
    char expr[] = "2 + 3 * 4 - 5";

    // Define an array to hold the result
    int result[2];

    // Initialize the error flag to 0
    int error = 0;

    // Parse the expression
    int parsed = parse_expression(expr, result, &error);

    // Check if the parsing was successful
    if (parsed == 1) {
        // Print the result
        print_result(result);
    } else {
        // Print an error message
        printf("Error: %s\n", expr);
    }

    return 0;
}