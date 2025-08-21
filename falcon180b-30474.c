//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define function prototypes
double add(int n, double x);
double subtract(int n, double x);
double multiply(int n, double x);
double divide(int n, double x);
double power(int n, double x);

// Define main function
int main() {
    int n;
    double x;
    char operation;

    printf("Enter an integer: ");
    scanf("%d", &n);

    printf("Enter an operation (+, -, *, /, ^): ");
    scanf(" %c", &operation);

    printf("Enter a number: ");
    scanf("%lf", &x);

    switch(operation) {
        case '+':
            printf("Result: %lf\n", add(n, x));
            break;
        case '-':
            printf("Result: %lf\n", subtract(n, x));
            break;
        case '*':
            printf("Result: %lf\n", multiply(n, x));
            break;
        case '/':
            printf("Result: %lf\n", divide(n, x));
            break;
        case '^':
            printf("Result: %lf\n", power(n, x));
            break;
        default:
            printf("Invalid operation.\n");
    }

    return 0;
}

// Define functions
double add(int n, double x) {
    if(n == 1) {
        return x + 1;
    } else {
        return add(n - 1, x) + 1;
    }
}

double subtract(int n, double x) {
    if(n == 1) {
        return x - 1;
    } else {
        return subtract(n - 1, x) - 1;
    }
}

double multiply(int n, double x) {
    if(n == 1) {
        return x * 1;
    } else {
        return x * multiply(n - 1, x);
    }
}

double divide(int n, double x) {
    if(n == 1) {
        return x / 1;
    } else {
        return x / divide(n - 1, x);
    }
}

double power(int n, double x) {
    if(n == 1) {
        return pow(x, 1);
    } else {
        return pow(x, n) * power(n - 1, x);
    }
}