//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_EXPR 128

// Enum for token types
typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_END,
    TOKEN_INVALID
} TokenType;

// Structure for tokens
typedef struct {
    TokenType type;
    union {
        double number;
        char operator;
    } value;
} Token;

// Function prototypes
Token getNextToken(const char **input);
double parseExpression(const char **input);
double parseTerm(const char **input);
double parseFactor(const char **input);
void printResult(double result);

// Main function where the journey begins
int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Peaceful Expression Evaluator!\n");
    printf("Please enter a mathematical expression (e.g., 3 + 5 * 2):\n");

    // Reading user input
    if (fgets(input, MAX_INPUT, stdin) == NULL) {
        printf("Error reading input.\n");
        return EXIT_FAILURE;
    }

    const char *p = input;
    double result = parseExpression(&p);
    
    if (result == -1) {
        printf("There was a problem parsing your expression. Please try again.\n");
    } else {
        printResult(result);
    }

    return EXIT_SUCCESS;
}

// Getting the next token from the input
Token getNextToken(const char **input) {
    while (isspace(**input)) {
        (*input)++;
    }

    Token token;
    if (isdigit(**input)) {
        token.type = TOKEN_NUMBER;
        token.value.number = strtod(*input, (char **)input);
    } else if (**input == '+' || **input == '-' || **input == '*' || **input == '/') {
        token.type = TOKEN_OPERATOR;
        token.value.operator = **input;
        (*input)++;
    } else if (**input == '\0' || **input == '\n') {
        token.type = TOKEN_END;
    } else {
        token.type = TOKEN_INVALID;
        (*input)++;
    }

    return token;
}

// Parsing full expression with addition and subtraction
double parseExpression(const char **input) {
    double result = parseTerm(input);
    if (result == -1) return -1;

    Token token = getNextToken(input);
    while (token.type == TOKEN_OPERATOR && 
           (token.value.operator == '+' || token.value.operator == '-')) {
        double nextTerm = parseTerm(input);
        if (nextTerm == -1) return -1;
        
        if (token.value.operator == '+') {
            result += nextTerm;
        } else {
            result -= nextTerm;
        }
        
        token = getNextToken(input);
    }

    return result;
}

// Parsing terms with multiplication and division
double parseTerm(const char **input) {
    double result = parseFactor(input);
    if (result == -1) return -1;

    Token token = getNextToken(input);
    while (token.type == TOKEN_OPERATOR && 
           (token.value.operator == '*' || token.value.operator == '/')) {
        double nextFactor = parseFactor(input);
        if (nextFactor == -1) return -1;

        if (token.value.operator == '*') {
            result *= nextFactor;
        } else {
            if (nextFactor == 0) {
                printf("Cannot divide by zero.\n");
                return -1;
            }
            result /= nextFactor;
        }

        token = getNextToken(input);
    }

    return result;
}

// Parsing individual factors (numbers)
double parseFactor(const char **input) {
    Token token = getNextToken(input);
    if (token.type == TOKEN_NUMBER) {
        return token.value.number;
    } else {
        printf("Invalid factor encountered.\n");
        return -1;
    }
}

// Printing the final result to the user
void printResult(double result) {
    printf("The result of your peaceful expression is: %.2f\n", result);
}