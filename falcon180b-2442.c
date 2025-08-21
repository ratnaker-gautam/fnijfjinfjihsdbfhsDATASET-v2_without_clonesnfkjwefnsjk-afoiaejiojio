//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
    char *name;
    int (*func)(int, int);
} operation;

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
    if (b == 0) {
        printf("Error: Division by zero\n");
        exit(1);
    }
    return a / b;
}

int power(int a, int b) {
    return pow(a, b);
}

int factorial(int a) {
    int result = 1;
    for (int i = 1; i <= a; i++) {
        result *= i;
    }
    return result;
}

int modulus(int a, int b) {
    return a % b;
}

int abs_value(int a) {
    return abs(a);
}

int square_root(int a) {
    return sqrt(a);
}

operation operations[] = {
    {"+", add},
    {"-", subtract},
    {"*", multiply},
    {"/", divide},
    {"^", power},
    {"!", factorial},
    {"%", modulus},
    {"|", abs_value},
    {"#", square_root}
};

int main() {
    int num1, num2, result, choice;
    char operation_symbol;

    printf("Enter first number: ");
    scanf("%d", &num1);

    printf("Enter second number: ");
    scanf("%d", &num2);

    printf("Enter operation (+, -, *, /, ^,!, %, |, #): ");
    scanf(" %c", &operation_symbol);

    result = operations[0].func(num1, num2);

    for (int i = 0; i < 9; i++) {
        if (operations[i].name[0] == operation_symbol) {
            result = operations[i].func(num1, num2);
            break;
        }
    }

    printf("Result: %d\n", result);

    return 0;
}