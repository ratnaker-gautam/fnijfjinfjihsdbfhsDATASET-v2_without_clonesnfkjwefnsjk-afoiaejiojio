//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: expert-level
/*
 * Scientific Calculator Implementation
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265359
#define E 2.71828182845

typedef struct {
    double num1;
    double num2;
    char operation;
} Calculation;

double getNumber(void) {
    double num;
    printf("Enter a number: ");
    scanf("%lf", &num);
    return num;
}

char getOperation(void) {
    char operation;
    printf("Enter an operation (+, -, *, /, ^): ");
    scanf(" %c", &operation);
    return operation;
}

double performOperation(Calculation calculation) {
    double result = 0.0;
    switch (calculation.operation) {
        case '+':
            result = calculation.num1 + calculation.num2;
            break;
        case '-':
            result = calculation.num1 - calculation.num2;
            break;
        case '*':
            result = calculation.num1 * calculation.num2;
            break;
        case '/':
            result = calculation.num1 / calculation.num2;
            break;
        case '^':
            result = pow(calculation.num1, calculation.num2);
            break;
        default:
            printf("Invalid operation\n");
            exit(1);
    }
    return result;
}

void printResult(double result) {
    printf("Result: %lf\n", result);
}

int main() {
    Calculation calculation;
    calculation.num1 = getNumber();
    calculation.num2 = getNumber();
    calculation.operation = getOperation();
    double result = performOperation(calculation);
    printResult(result);
    return 0;
}