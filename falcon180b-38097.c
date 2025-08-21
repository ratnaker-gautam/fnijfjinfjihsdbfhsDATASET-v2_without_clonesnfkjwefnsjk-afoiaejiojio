//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

// Define the maximum length of an expression
#define MAX_LENGTH 100

// Define the data structure for the calculator
typedef struct {
    char expression[MAX_LENGTH]; // The current expression
    double result; // The result of the expression
} Calculator;

// Initialize the calculator
void initCalculator(Calculator* calc) {
    strcpy(calc->expression, "");
    calc->result = 0;
}

// Clear the expression and result
void clearCalculator(Calculator* calc) {
    strcpy(calc->expression, "");
    calc->result = 0;
}

// Print the current expression
void printExpression(Calculator* calc) {
    printf("Expression: %s\n", calc->expression);
}

// Print the current result
void printResult(Calculator* calc) {
    printf("Result: %f\n", calc->result);
}

// Evaluate the current expression and update the result
void evaluateExpression(Calculator* calc) {
    char* endptr;
    calc->result = strtod(calc->expression, &endptr);
    if (endptr == calc->expression) {
        printf("Invalid expression.\n");
        calc->result = 0;
    }
}

// Add a character to the expression
void addCharacter(Calculator* calc, char c) {
    if (strlen(calc->expression) >= MAX_LENGTH - 1) {
        printf("Expression too long.\n");
        return;
    }
    strcat(calc->expression, c);
}

// Add a number to the expression
void addNumber(Calculator* calc, double num) {
    char buf[20];
    snprintf(buf, 20, "%f", num);
    strcat(calc->expression, buf);
}

// Handle a key press
void handleKeyPress(Calculator* calc, int key) {
    switch (key) {
        case '0'...'9':
            addNumber(calc, key - '0');
            break;
        case '+':
        case '-':
        case '*':
        case '/':
            addCharacter(calc, key);
            break;
        case '.':
            if (strchr(calc->expression, '.') == NULL) {
                addCharacter(calc, '.');
            }
            break;
        case '=':
            evaluateExpression(calc);
            break;
        case 'c':
        case 'C':
            clearCalculator(calc);
            break;
        case 'p':
        case 'P':
            printExpression(calc);
            break;
        case 'r':
        case 'R':
            printResult(calc);
            break;
        default:
            break;
    }
}

// Main function
int main() {
    Calculator calc;
    initCalculator(&calc);

    while (1) {
        char c = getchar();
        handleKeyPress(&calc, c);
        printf("Expression: %s\n", calc.expression);
    }

    return 0;
}