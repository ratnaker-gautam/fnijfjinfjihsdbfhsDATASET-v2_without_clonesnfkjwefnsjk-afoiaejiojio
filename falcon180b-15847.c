//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int num1, num2, choice;
    double result;
    char operation;

    printf("Enter the first number: ");
    scanf("%d", &num1);

    printf("Enter the second number: ");
    scanf("%d", &num2);

    printf("Enter the operation you want to perform (+, -, *, /, ^): ");
    scanf(" %c", &operation);

    switch(operation) {
        case '+':
            result = num1 + num2;
            printf("The result is %lf\n", result);
            break;
        case '-':
            result = num1 - num2;
            printf("The result is %lf\n", result);
            break;
        case '*':
            result = num1 * num2;
            printf("The result is %lf\n", result);
            break;
        case '/':
            if(num2!= 0) {
                result = num1 / num2;
                printf("The result is %lf\n", result);
            } else {
                printf("Error! Division by zero is not allowed.\n");
            }
            break;
        case '^':
            result = pow(num1, num2);
            printf("The result is %lf\n", result);
            break;
        default:
            printf("Invalid operation! Please try again.\n");
            exit(1);
    }

    return 0;
}