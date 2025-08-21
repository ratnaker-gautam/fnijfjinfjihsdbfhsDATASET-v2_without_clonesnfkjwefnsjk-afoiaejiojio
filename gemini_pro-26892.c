//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to get user input
double get_number(void) {
    double num;
    printf("Enter a number: ");
    scanf("%lf", &num);
    return num;
}

// Function to perform basic operations
double basic_operation(double num1, double num2, char op) {
    switch (op) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if (num2 == 0) {
                printf("Error: division by zero\n");
                return NAN;
            }
            return num1 / num2;
        default:
            printf("Error: invalid operator\n");
            return NAN;
    }
}

// Function to perform advanced operations
double advanced_operation(double num, char op) {
    switch (op) {
        case 's':
            return sin(num);
        case 'c':
            return cos(num);
        case 't':
            return tan(num);
        case 'l':
            return log(num);
        case 'e':
            return exp(num);
        default:
            printf("Error: invalid operator\n");
            return NAN;
    }
}

// Main function
int main(void) {
    // Get user input
    double num1 = get_number();
    char op;
    printf("Enter an operator (+, -, *, /, s, c, t, l, e): ");
    scanf(" %c", &op);
    double num2 = 0;
    if (op != 's' && op != 'c' && op != 't' && op != 'l' && op != 'e') {
        num2 = get_number();
    }

    // Perform the operation
    double result;
    if (op == '+' || op == '-' || op == '*' || op == '/') {
        result = basic_operation(num1, num2, op);
    } else {
        result = advanced_operation(num1, op);
    }

    // Print the result
    if (!isnan(result)) {
        printf("Result: %lf\n", result);
    }

    return 0;
}