//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: single-threaded
/* This is a simple C implementation of a scientific calculator.
* It supports basic arithmetic operations, square root, power,
* and factorial functions.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double num1, num2, result;
    char operation;

    // Loop until user enters 'q' to quit
    while (1) {
        printf("Enter an operation (+, -, *, /, sqrt, ^,!): ");
        scanf("%c", &operation);

        if (operation == 'q') {
            break;
        } else if (operation == '+') {
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 + num2;
            printf("Result: %lf\n", result);
        } else if (operation == '-') {
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 - num2;
            printf("Result: %lf\n", result);
        } else if (operation == '*') {
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 * num2;
            printf("Result: %lf\n", result);
        } else if (operation == '/') {
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            if (num2 == 0) {
                printf("Error: Division by zero\n");
            } else {
                result = num1 / num2;
                printf("Result: %lf\n", result);
            }
        } else if (operation =='s' || operation == 'S') {
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = sqrt(num1);
            printf("Result: %lf\n", result);
        } else if (operation == 'p' || operation == 'P') {
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("Enter an exponent: ");
            scanf("%lf", &num2);
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
        } else if (operation == 'f' || operation == 'F') {
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = tgamma(num1 + 1);
            printf("Result: %lf\n", result);
        } else {
            printf("Invalid operation\n");
        }
    }

    return 0;
}