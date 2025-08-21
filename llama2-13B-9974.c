//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159
#define EULER_NUMBER 0.57721566490153286060651209

void main() {
    int num1, num2, sum, diff, mult, div;
    float ratio, average;
    char op;

    printf("Welcome to the Arithmetic Wonderland!\n");

    do {
        printf("Select an operation (+, -, *, /, or ^): ");
        scanf(" %c", &op);

        switch (op) {
            case '+':
                printf("Enter two numbers: ");
                scanf("%d%d", &num1, &num2);
                sum = num1 + num2;
                printf("The sum is %d\n", sum);
                break;

            case '-':
                printf("Enter two numbers: ");
                scanf("%d%d", &num1, &num2);
                diff = num1 - num2;
                printf("The difference is %d\n", diff);
                break;

            case '*':
                printf("Enter two numbers: ");
                scanf("%d%d", &num1, &num2);
                mult = num1 * num2;
                printf("The product is %d\n", mult);
                break;

            case '/':
                printf("Enter two numbers: ");
                scanf("%d%d", &num1, &num2);
                div = num1 / num2;
                printf("The quotient is %d\n", div);
                break;

            case '^':
                printf("Enter two numbers: ");
                scanf("%d%d", &num1, &num2);
                ratio = pow(num1, num2);
                printf("The power is %f\n", ratio);
                break;

            default:
                printf("Invalid operation. Please try again.\n");
                break;
        }
    } while (op != 'q');

    printf("Thank you for playing the Arithmetic Wonderland! The Euler's number is %f\n", EULER_NUMBER);

    return 0;
}