//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_LENGTH 100

// Function to evaluate a mathematical expression
double evaluate(char* expression) {
    int i = 0, j = 0, k = 0;
    double num1, num2, result = 0;
    char operator;

    // Skip leading spaces
    while (isspace(expression[i])) {
        i++;
    }

    // Evaluate the expression
    while (expression[i]!= '\0') {
        if (isdigit(expression[i])) {
            // Number
            num1 = 0;
            while (isdigit(expression[i])) {
                num1 = num1 * 10 + (expression[i] - '0');
                i++;
            }
            result += num1;
        } else if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || expression[i] == '/') {
            // Operator
            operator = expression[i];
            i++;
        } else if (expression[i] == '(') {
            // Opening parenthesis
            i++;
            j = evaluate(expression + i);
            i = j;
        } else if (expression[i] == ')') {
            // Closing parenthesis
            return result;
        } else {
            // Invalid character
            printf("Invalid character: %c\n", expression[i]);
            return 0;
        }
    }

    return result;
}

int main() {
    char expression[MAX_LENGTH];
    int i = 0;

    // Get the mathematical expression from the user
    printf("Enter a mathematical expression: ");
    fgets(expression, MAX_LENGTH, stdin);

    // Evaluate the expression
    double result = evaluate(expression);

    // Print the result
    if (result == 0) {
        printf("Error evaluating expression.\n");
    } else {
        printf("Result: %.2f\n", result);
    }

    return 0;
}