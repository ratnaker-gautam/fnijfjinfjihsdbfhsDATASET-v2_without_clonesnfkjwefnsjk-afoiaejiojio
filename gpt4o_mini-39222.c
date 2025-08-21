//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPR_LENGTH 100

// Function prototypes
void getInput(char *expr);
int isValidExpression(const char *expr);
int isOperator(char c);
int precedence(char op);
void parseExpression(const char *expr);

int main() {
    char expression[MAX_EXPR_LENGTH];

    getInput(expression);

    if (isValidExpression(expression)) {
        printf("Expression is valid. Parsing...\n");
        parseExpression(expression);
    } else {
        printf("Invalid expression! Please check the syntax.\n");
    }

    return 0;
}

// Function to get input from user
void getInput(char *expr) {
    printf("Enter a mathematical expression (e.g., 3 + 5 * (2 - 1)): ");
    fgets(expr, MAX_EXPR_LENGTH, stdin);
    
    // Remove newline character from the input
    size_t len = strlen(expr);
    if (len > 0 && expr[len - 1] == '\n') {
        expr[len - 1] = '\0';
    }
}

// Function to validate the expression
int isValidExpression(const char *expr) {
    int parenCount = 0;
    int prevCharWasOperator = 1; // Start as if last char was an operator
    char c;

    for (int i = 0; expr[i] != '\0'; i++) {
        c = expr[i];

        if (isspace(c)) {
            continue; // Ignore whitespace
        } else if (isdigit(c)) {
            prevCharWasOperator = 0; // A number is found
        } else if (isOperator(c)) {
            if (prevCharWasOperator) {
                return 0; // Two operators in a row
            }
            prevCharWasOperator = 1; // An operator was last
        } else if (c == '(') {
            parenCount++;
            prevCharWasOperator = 1; // Mark as operator for next character
        } else if (c == ')') {
            parenCount--;
            if (parenCount < 0) {
                return 0; // More closing than opening parentheses
            }
            prevCharWasOperator = 0; // A closing parenthesis does not count as operator
        } else {
            return 0; // Invalid character
        }
    }

    return (parenCount == 0 && !prevCharWasOperator); // Ensure no unclosed parentheses and no trailing operator
}

// Function to check if a character is an operator
int isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

// Function to return precedence of operators
int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            return 0;
    }
}

// Function to parse the expression
void parseExpression(const char *expr) {
    int i = 0;
    while (expr[i] != '\0') {
        if (isdigit(expr[i])) {
            // Print out the number
            while (isdigit(expr[i])) {
                putchar(expr[i]);
                i++;
            }
            putchar('\n');
        } else if (isOperator(expr[i])) {
            // Print out the operator
            putchar(expr[i]);
            putchar('\n');
            i++;
        } else {
            i++; // Skip spaces and handle parentheses or invalid
        }
    }
}