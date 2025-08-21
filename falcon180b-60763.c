//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {

    double num1, num2, result;
    char operation;

    printf("Welcome to Romantic Calculator!\n\n");

    do {
        printf("Enter the first number: ");
        scanf("%lf", &num1);
        printf("Enter the second number: ");
        scanf("%lf", &num2);
        printf("Enter the operation (+, -, *, /): ");
        scanf(" %c", &operation);

        switch(operation) {
            case '+':
                result = num1 + num2;
                printf("The result is %.2lf\n", result);
                break;
            case '-':
                result = num1 - num2;
                printf("The result is %.2lf\n", result);
                break;
            case '*':
                result = num1 * num2;
                printf("The result is %.2lf\n", result);
                break;
            case '/':
                if(num2!= 0) {
                    result = num1 / num2;
                    printf("The result is %.2lf\n", result);
                } else {
                    printf("Error: Division by zero!\n");
                }
                break;
            case '^':
                result = pow(num1, num2);
                printf("The result is %.2lf\n", result);
                break;
            case's':
                result = sin(num1);
                printf("The result is %.2lf\n", result);
                break;
            case 'c':
                result = cos(num1);
                printf("The result is %.2lf\n", result);
                break;
            case 't':
                result = tan(num1);
                printf("The result is %.2lf\n", result);
                break;
            case 'l':
                result = log(num1);
                printf("The result is %.2lf\n", result);
                break;
            case 'e':
                result = exp(num1);
                printf("The result is %.2lf\n", result);
                break;
            default:
                printf("Error: Invalid operation!\n");
        }

        printf("\nDo you want to continue? (y/n): ");
        scanf(" %c", &operation);

    } while(operation == 'y' || operation == 'Y');

    printf("\nThank you for using Romantic Calculator!\n");

    return 0;
}