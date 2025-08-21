//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT 100

typedef struct {
    char operation[10];
    double (*func)(double);
} FunctionMapping;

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
        printf("Error: Division by zero.\n");
        return NAN;
    }
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double logarithm(double value) {
    if (value <= 0) {
        printf("Error: Logarithm of a non-positive number.\n");
        return NAN;
    }
    return log(value);
}

double sin_function(double angle) {
    return sin(angle);
}

double cos_function(double angle) {
    return cos(angle);
}

double tan_function(double angle) {
    return tan(angle);
}

void print_help() {
    printf("Welcome to the Scientific Calculator!\n");
    printf("Available operations:\n");
    printf("  1. Add (+)\n");
    printf("  2. Subtract (-)\n");
    printf("  3. Multiply (*?)\n");
    printf("  4. Divide (/)\n");
    printf("  5. Power (^)\n");
    printf("  6. Logarithm (log)\n");
    printf("  7. Sine (sin)\n");
    printf("  8. Cosine (cos)\n");
    printf("  9. Tangent (tan)\n");
    printf("  10. Exit\n");
}

double calculate_two_operand(char operator[], double a, double b) {
    switch (operator[0]) {
        case '+': return add(a, b);
        case '-': return subtract(a, b);
        case '*': return multiply(a, b);
        case '/': return divide(a, b);
        case '^': return power(a, b);
        default: printf("Invalid operator.\n"); return NAN;
    }
}

int main() {
    char input[MAX_INPUT];
    double a, b, result;
    char operator[10];
    
    print_help();
    
    while (1) {
        printf("Enter operation (or 'help' for list of operations): ");
        fgets(input, MAX_INPUT, stdin);
        
        if (sscanf(input, "%lf %s %lf", &a, operator, &b) == 3) {
            result = calculate_two_operand(operator, a, b);
            printf("Result: %.2lf\n", result);
        } else if (sscanf(input, "%s %lf", operator, &a) == 2) {
            if (strcmp(operator, "log") == 0) {
                result = logarithm(a);
                printf("Result: %.2lf\n", result);
            } else if (strcmp(operator, "sin") == 0) {
                result = sin_function(a);
                printf("Result: %.2lf\n", result);
            } else if (strcmp(operator, "cos") == 0) {
                result = cos_function(a);
                printf("Result: %.2lf\n", result);
            } else if (strcmp(operator, "tan") == 0) {
                result = tan_function(a);
                printf("Result: %.2lf\n", result);
            } else {
                printf("Unknown operator. Type 'help' for the list of operations.\n");
            }
        } else if (strcmp(input, "help\n") == 0) {
            print_help();
        } else if (strcmp(input, "exit\n") == 0) {
            printf("Exiting the calculator.\n");
            break;
        } else {
            printf("Invalid input. Type 'help' for help.\n");
        }
    }
    
    return 0;
}