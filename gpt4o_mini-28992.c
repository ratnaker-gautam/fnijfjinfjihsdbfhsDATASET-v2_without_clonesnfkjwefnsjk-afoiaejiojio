//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_EXPRESSION 256

void print_help() {
    printf("Scientific Calculator\n");
    printf("Usage: [operation] [operand1] [operand2]\n");
    printf("Operations:\n");
    printf("+  - Addition\n");
    printf("-  - Subtraction\n");
    printf("*  - Multiplication\n");
    printf("/  - Division\n");
    printf("^  - Power\n");
    printf("s  - Sine (degree)\n");
    printf("c  - Cosine (degree)\n");
    printf("t  - Tangent (degree)\n");
    printf("l  - Logarithm (base e)\n");
    printf("h  - Help\n");
    printf("q  - Quit\n");
}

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
        fprintf(stderr, "Error: Division by zero\n");
        exit(1);
    }
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

double sin_degree(double angle) {
    return sin(angle * M_PI / 180.0);
}

double cos_degree(double angle) {
    return cos(angle * M_PI / 180.0);
}

double tan_degree(double angle) {
    return tan(angle * M_PI / 180.0);
}

double logarithm(double a) {
    if (a <= 0) {
        fprintf(stderr, "Error: Logarithm undefined for non-positive numbers\n");
        exit(1);
    }
    return log(a);
}

int main() {
    char operation;
    double operand1, operand2;
    
    print_help();
    
    while (1) {
        printf("\nEnter operation: ");
        scanf(" %c", &operation);
        
        if (operation == 'q') {
            printf("Exiting calculator. Goodbye!\n");
            break;
        }
        
        if (operation == 'h') {
            print_help();
            continue;
        }

        if (operation == 's' || operation == 'c' || operation == 't' || operation == 'l') {
            printf("Enter angle (in degrees): ");
            scanf("%lf", &operand1);
            switch (operation) {
                case 's':
                    printf("sin(%.2f) = %.5f\n", operand1, sin_degree(operand1));
                    break;
                case 'c':
                    printf("cos(%.2f) = %.5f\n", operand1, cos_degree(operand1));
                    break;
                case 't':
                    printf("tan(%.2f) = %.5f\n", operand1, tan_degree(operand1));
                    break;
                case 'l':
                    printf("log(%.2f) = %.5f\n", operand1, logarithm(operand1));
                    break;
            }
            continue;
        }
        
        printf("Enter first operand: ");
        scanf("%lf", &operand1);
        printf("Enter second operand: ");
        scanf("%lf", &operand2);
        
        switch (operation) {
            case '+':
                printf("%.2f + %.2f = %.5f\n", operand1, operand2, add(operand1, operand2));
                break;
            case '-':
                printf("%.2f - %.2f = %.5f\n", operand1, operand2, subtract(operand1, operand2));
                break;
            case '*':
                printf("%.2f * %.2f = %.5f\n", operand1, operand2, multiply(operand1, operand2));
                break;
            case '/':
                printf("%.2f / %.2f = %.5f\n", operand1, operand2, divide(operand1, operand2));
                break;
            case '^':
                printf("%.2f ^ %.2f = %.5f\n", operand1, operand2, power(operand1, operand2));
                break;
            default:
                fprintf(stderr, "Error: Invalid operation\n");
                break;
        }
    }
    return 0;
}