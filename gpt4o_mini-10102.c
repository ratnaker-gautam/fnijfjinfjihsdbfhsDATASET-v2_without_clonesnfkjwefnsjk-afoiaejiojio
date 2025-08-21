//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_EXPRESSIONS 100
#define MAX_LENGTH 50

// Function prototypes
void evaluate_expressions(char expressions[MAX_EXPRESSIONS][MAX_LENGTH], int count);
double evaluate_expression(const char *expression);
int string_to_expression(const char *input, char *output);
int is_operator(char c);
double apply_operation(double a, double b, char operator);

// Main entry point of the program
int main() {
    char expressions[MAX_EXPRESSIONS][MAX_LENGTH];
    int count = 0;

    printf("Enter mathematical expressions (type 'exit' to finish):\n");
    
    // Loop to read expressions
    while (count < MAX_EXPRESSIONS) {
        char input[MAX_LENGTH];
        printf("Expression %d: ", count + 1);
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Store the expression
        string_to_expression(input, expressions[count]);
        count++;
    }

    // Evaluate and display the expressions
    evaluate_expressions(expressions, count);
    
    return 0;
}

// Function to evaluate all expressions
void evaluate_expressions(char expressions[MAX_EXPRESSIONS][MAX_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        double result = evaluate_expression(expressions[i]);
        printf("Result of '%s' = %lf\n", expressions[i], result);
    }
}

// Function to evaluate a single mathematical expression
double evaluate_expression(const char *expression) {
    double result = 0.0;
    char temp[MAX_LENGTH];
    int temp_index = 0;

    // Process the expression
    for (int i = 0; expression[i] != '\0'; i++) {
        if (is_operator(expression[i])) {
            temp[temp_index] = '\0';
            double current_value = atof(temp);
            if (i == 0) {
                result = current_value; // Initialize result with the first number
            } else {
                result = apply_operation(result, current_value, expression[i - 1]);
            }
            temp_index = 0; // Reset temp_index for next number
        } else {
            temp[temp_index++] = expression[i];
        }
    }
    temp[temp_index] = '\0';
    // Final operation for the last number
    if (temp_index > 0) {
        result = apply_operation(result, atof(temp), expression[strlen(expression) - 2]);
    }
    
    return result;
}

// Function to convert input string to expression format (removes spaces)
int string_to_expression(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] != ' ') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';
    return j;
}

// Function to check if a character is an operator
int is_operator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Function to apply an operator to two operands
double apply_operation(double a, double b, char operator) {
    switch (operator) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return (b != 0) ? a / b : 0.0; // Avoid division by zero
        default: return 0.0; // Should not reach here
    }
}