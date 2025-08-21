//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100

// Function to clear the input buffer
void clear_buffer() {
    char c;
    do {
        c = getchar();
    } while (c!= '\n' && c!= EOF);
}

// Function to check if a character is a digit
int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

// Function to perform a basic arithmetic operation
double perform_operation(char operation, double num1, double num2) {
    switch (operation) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if (num2 == 0) {
                printf("Error: Division by zero\n");
                return 0;
            }
            return num1 / num2;
        default:
            printf("Invalid operation\n");
            return 0;
    }
}

// Function to evaluate a mathematical expression
double evaluate_expression(char *expression) {
    char *token;
    double num1, num2;
    char operation;

    // Initialize variables
    num1 = 0;
    num2 = 0;
    operation = '\0';

    // Tokenize the expression
    token = strtok(expression, " ");
    while (token!= NULL) {
        // Check if token is a number
        if (is_digit(token[0])) {
            num1 = atof(token);
        } else if (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/') {
            operation = token[0];
        } else {
            printf("Invalid token: %s\n", token);
            return 0;
        }
        token = strtok(NULL, " ");
    }

    // Check if there are enough operands
    if (num2 == 0) {
        printf("Not enough operands\n");
        return 0;
    }

    // Perform the operation
    return perform_operation(operation, num1, num2);
}

int main() {
    char input[MAX_LINE_LENGTH];
    double result;

    printf("Enter a mathematical expression: ");
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Evaluate the expression
    result = evaluate_expression(input);

    // Print the result
    if (result!= 0) {
        printf("Result: %.2f\n", result);
    }

    return 0;
}