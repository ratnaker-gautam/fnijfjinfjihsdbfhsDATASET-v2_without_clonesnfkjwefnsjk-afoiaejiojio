//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_SIZE 100
#define MAX_EXPR_SIZE 100
#define MAX_VAR_SIZE 26

typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_VARIABLE,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    union {
        double number;
        char operator;
        char variable;
    } value;
} Token;

Token tokens[MAX_EXPR_SIZE];
int tokenCount = 0;

void nextToken(const char **expr) {
    while (isspace(**expr)) (*expr)++;
    
    if (**expr == '\0') {
        tokens[tokenCount].type = TOKEN_END;
        return;
    }

    if (isdigit(**expr)) {
        tokens[tokenCount].type = TOKEN_NUMBER;
        tokens[tokenCount].value.number = strtod(*expr, (char **)expr);
    } else if (isalpha(**expr)) {
        tokens[tokenCount].type = TOKEN_VARIABLE;
        tokens[tokenCount].value.variable = **expr;
        (*expr)++;
    } else {
        tokens[tokenCount].type = TOKEN_OPERATOR;
        tokens[tokenCount].value.operator = **expr;
        (*expr)++;
    }
    tokenCount++;
}

void tokenize(const char *expr) {
    const char *p = expr;
    while (*p != '\0') {
        nextToken(&p);
    }
}

double evaluateExpression(int *index) {
    double result = 0;
    char operation = '+';

    while (tokens[*index].type != TOKEN_END) {
        if (tokens[*index].type == TOKEN_NUMBER) {
            double number = tokens[*index].value.number;
            if (operation == '+') {
                result += number;
            } else if (operation == '-') {
                result -= number;
            } else if (operation == '*') {
                result *= number;
            } else if (operation == '/') {
                if (number != 0) {
                    result /= number;
                } else {
                    fprintf(stderr, "Error: Division by zero\n");
                    exit(EXIT_FAILURE);
                }
            }
            (*index)++;
        } else if (tokens[*index].type == TOKEN_OPERATOR) {
            operation = tokens[*index].value.operator;
            (*index)++;
        }
    }

    return result;
}

void calculate(const char *expr) {
    tokenize(expr);
    int index = 0;
    double result = evaluateExpression(&index);
    printf("Result: %.2f\n", result);
}

void readAndCalculate() {
    char buffer[MAX_EXPR_SIZE];
    printf("Enter a mathematical expression using +, -, *, / :\n");
    if (fgets(buffer, MAX_EXPR_SIZE, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';  // Remove newline
        calculate(buffer);
    }
}

int main() {
    printf("Welcome to the C Syntax Mathematical Parser\n");
    char choice;
    do {
        readAndCalculate();
        printf("Do you want to evaluate another expression? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // clear input buffer
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the parser!\n");
    return 0;
}