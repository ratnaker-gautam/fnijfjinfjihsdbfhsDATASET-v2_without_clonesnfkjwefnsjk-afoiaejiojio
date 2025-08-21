//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY 10

// Function prototypes
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double a, double b);
double square_root(double a);
double factorial(double a);

// History stack
double history[MAX_HISTORY];
int history_index = 0;

// Main function
int main() {
    // Variables
    double a, b, result;
    char op;

    // Loop until the user exits
    while (1) {
        // Display the history
        printf("History:\n");
        for (int i = 0; i < history_index; i++) {
            printf("%f\n", history[i]);
        }

        // Prompt the user for input
        printf("> ");
        scanf("%lf %c %lf", &a, &op, &b);

        // Perform the calculation
        switch (op) {
            case '+':
                result = add(a, b);
                break;
            case '-':
                result = subtract(a, b);
                break;
            case '*':
                result = multiply(a, b);
                break;
            case '/':
                result = divide(a, b);
                break;
            case '^':
                result = power(a, b);
                break;
            case 's':
                result = square_root(a);
                break;
            case '!':
                result = factorial(a);
                break;
            case 'q':
                return 0;
            default:
                printf("Invalid operator.\n");
                continue;
        }

        // Push the result onto the history stack
        if (history_index < MAX_HISTORY) {
            history[history_index++] = result;
        }

        // Display the result
        printf("= %f\n", result);
    }

    return 0;
}

// Function definitions
double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    if (b == 0) {
        printf("Cannot divide by zero.\n");
        return NAN;
    }
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

double square_root(double a) {
    if (a < 0) {
        printf("Cannot take the square root of a negative number.\n");
        return NAN;
    }
    return sqrt(a);
}

double factorial(double a) {
    if (a < 0) {
        printf("Cannot take the factorial of a negative number.\n");
        return NAN;
    }
    double result = 1;
    for (int i = 1; i <= a; i++) {
        result *= i;
    }
    return result;
}