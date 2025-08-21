//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

char* expression;  // Pointer to the input expression
int currentIndex;  // Current index in the expression

/* Function to skip whitespace characters */
void skipWhitespace() {
    while (isspace(expression[currentIndex])) {
        currentIndex++;
    }
}

/* Function to parse numbers */
double parseNumber() {
    skipWhitespace();
    double result = 0.0;
    while (isdigit(expression[currentIndex]) || expression[currentIndex] == '.') {
        if (expression[currentIndex] == '.') {
            currentIndex++;
            double decimalPlace = 0.1;
            while (isdigit(expression[currentIndex])) {
                result += (expression[currentIndex] - '0') * decimalPlace;
                decimalPlace *= 0.1;
                currentIndex++;
            }
            return result;
        }
        result = result * 10.0 + (expression[currentIndex] - '0');
        currentIndex++;
    }
    return result;
}

/* Forward declarations of parsing functions */
double parseExpression();
double parseTerm();
double parseFactor();

/* Function to parse expressions (handles + and -) */
double parseExpression() {
    double result = parseTerm();
    skipWhitespace();
    
    while (expression[currentIndex] == '+' || expression[currentIndex] == '-') {
        char operator = expression[currentIndex++];
        if (operator == '+') {
            result += parseTerm();
        } else if (operator == '-') {
            result -= parseTerm();
        }
        skipWhitespace();
    }
    
    return result;
}

/* Function to parse terms (handles * and /) */
double parseTerm() {
    double result = parseFactor();
    skipWhitespace();
    
    while (expression[currentIndex] == '*' || expression[currentIndex] == '/') {
        char operator = expression[currentIndex++];
        if (operator == '*') {
            result *= parseFactor();
        } else if (operator == '/') {
            double divisor = parseFactor();
            if (divisor == 0.0) {
                fprintf(stderr, "Error: Division by zero.\n");
                exit(EXIT_FAILURE);
            }
            result /= divisor;
        }
        skipWhitespace();
    }
    
    return result;
}

/* Function to parse individual factors (numbers or parentheses) */
double parseFactor() {
    skipWhitespace();
    if (expression[currentIndex] == '(') {
        currentIndex++;  // Skip '('
        double result = parseExpression();
        if (expression[currentIndex] == ')') {
            currentIndex++;  // Skip ')'
            return result;
        } else {
            fprintf(stderr, "Error: Missing closing parenthesis.\n");
            exit(EXIT_FAILURE);
        }
    }
    return parseNumber();
}

/* Main function to read input and invoke the parser */
int main() {
    expression = (char*)malloc(256 * sizeof(char));  // Dynamic allocation for the expression
    if (expression == NULL) {
        perror("Failed to allocate memory");
        return EXIT_FAILURE;
    }
    
    printf("Enter a mathematical expression: ");
    fgets(expression, 256, stdin);
    
    currentIndex = 0;  // Initialize the current index
    double result = parseExpression();
    
    // Check if there are any remaining tokens that are not parsed
    skipWhitespace();
    if (expression[currentIndex] != '\0' && expression[currentIndex] != '\n') {
        fprintf(stderr, "Error: Invalid syntax starting from '%s'.\n", &expression[currentIndex]);
        free(expression);
        exit(EXIT_FAILURE);
    }
    
    printf("Result: %.2f\n", result);
    free(expression);  // Free the allocated memory
    return EXIT_SUCCESS;
}