//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    double (*op)(double, double);
    char operator;
    double value;
} Calculator;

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
        return -1;
    }
    return a / b;
}

int main() {
    char buffer[MAX_BUFFER_SIZE];
    double result = 0;
    int i = 0;
    Calculator calc;

    calc.op = add;
    calc.operator = '+';
    calc.value = 10.0;

    printf("Enter an expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    for (i = 0; buffer[i] != '\0'; i++) {
        switch (buffer[i]) {
            case '+':
                calc.op = add;
                break;
            case '-':
                calc.op = subtract;
                break;
            case '*':
                calc.op = multiply;
                break;
            case '/':
                calc.op = divide;
                break;
            default:
                break;
        }

        if (buffer[i] >= '0' && buffer[i] <= '9') {
            calc.value = calc.value * 10 + buffer[i] - '0';
        }

        if (buffer[i + 1] == '\0') {
            result = calc.op(calc.value, result);
        }
    }

    if (result != -1) {
        printf("The result is: %.2lf\n", result);
    } else {
        printf("Error: division by zero is not allowed.\n");
    }

    return 0;
}