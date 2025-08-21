//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
int add(int a, int b);
int subtract(int a, int b);
int multiply(int a, int b);
int divide(int a, int b);
int modulo(int a, int b);
int power(int a, int b);
int square(int a);
int square_root(int a);
int absolute(int a);

// Main function
int main() {
    int num1, num2;
    char operation;

    printf("Enter two integers separated by space: ");
    scanf("%d %d", &num1, &num2);
    printf("Enter the operation (+, -, *, /, ^, s, r): ");
    scanf(" %c", &operation);

    switch(operation) {
        case '+':
            printf("Result: %d\n", add(num1, num2));
            break;
        case '-':
            printf("Result: %d\n", subtract(num1, num2));
            break;
        case '*':
            printf("Result: %d\n", multiply(num1, num2));
            break;
        case '/':
            printf("Result: %d\n", divide(num1, num2));
            break;
        case '^':
            printf("Result: %d\n", power(num1, num2));
            break;
        case's':
            printf("Result: %d\n", square(num1));
            break;
        case 'r':
            printf("Result: %d\n", square_root(num1));
            break;
        case 'a':
            printf("Result: %d\n", absolute(num1));
            break;
        default:
            printf("Invalid operation.\n");
    }

    return 0;
}

// Function definitions
int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if(b == 0) {
        printf("Error: Division by zero.\n");
        exit(1);
    }
    return a / b;
}

int modulo(int a, int b) {
    return a % b;
}

int power(int a, int b) {
    return pow(a, b);
}

int square(int a) {
    return a * a;
}

int square_root(int a) {
    return sqrt(a);
}

int absolute(int a) {
    return abs(a);
}