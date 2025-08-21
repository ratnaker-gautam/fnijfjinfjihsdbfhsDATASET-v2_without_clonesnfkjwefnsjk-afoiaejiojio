//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_EXPR_SIZE 128

// Function prototypes
void sanitize_input(char *input);
int evaluate_expression(const char *expr);
int is_valid_character(char c);

int main() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];

    printf("Welcome to the Mathematical Expression Evaluator!\n");
    printf("Please enter a mathematical expression (e.g., 3 + 4 * 2): \n");

    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Sanitize user input
        sanitize_input(user_input);
        
        // Copy sanitized input
        strncpy(sanitized_input, user_input, MAX_INPUT_SIZE);

        // Evaluate the sanitized expression
        int result = evaluate_expression(sanitized_input);
        printf("Result: %d\n", result);
    } else {
        printf("Input error!\n");
    }

    return 0;
}

// Function to sanitize user input
void sanitize_input(char *input) {
    char temp[MAX_INPUT_SIZE];
    int index = 0;

    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_SIZE; i++) {
        if (is_valid_character(input[i])) {
            temp[index++] = input[i];
        }
    }
    temp[index] = '\0';
    strcpy(input, temp);
}

// Function to check if the character is valid
int is_valid_character(char c) {
    return isdigit(c) || c == '+' || c == '-' || c == '*' || c == '/' || c == ' ' || c == '(' || c == ')';
}

// Function to evaluate a simplified expression
int evaluate_expression(const char *expr) {
    int result = 0;
    int current_number = 0;
    char operation = '+';

    for (int i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];

        if (isdigit(c)) {
            current_number = current_number * 10 + (c - '0');
        }

        // Check for operations
        if (!isdigit(c) && !isspace(c) || expr[i + 1] == '\0') {
            switch (operation) {
                case '+':
                    result += current_number;
                    break;
                case '-':
                    result -= current_number;
                    break;
                case '*':
                    result *= current_number;
                    break;
                case '/':
                    if (current_number != 0) {
                        result /= current_number;
                    } else {
                        printf("Error: Division by zero!\n");
                        exit(EXIT_FAILURE);
                    }
                    break;
            }
            operation = c; // update operation
            current_number = 0; // reset number for next operation
        }
    }
    return result;
}