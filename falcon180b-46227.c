//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
        printf("Error: Division by zero\n");
        exit(1);
    }
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

double square_root(double a) {
    return sqrt(a);
}

int main() {
    double a, b, result;
    char operation;

    printf("Enter a mathematical expression in the format 'a operator b':\n");
    scanf("%lf %c %lf", &a, &operation, &b);

    switch (operation) {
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
        case's':
            result = square_root(a);
            break;
        default:
            printf("Error: Invalid operator\n");
            exit(1);
    }

    printf("Result: %lf\n", result);

    return 0;
}