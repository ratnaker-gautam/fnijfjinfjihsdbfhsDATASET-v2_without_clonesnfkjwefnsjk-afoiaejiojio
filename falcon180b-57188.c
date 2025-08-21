//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: grateful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>

int main() {
    char input[100];
    int flag = 0;
    double num1 = 0, num2 = 0, result = 0;
    char operator;

    printf("Enter the first number: ");
    scanf("%lf", &num1);
    printf("Enter the operator: ");
    scanf(" %c", &operator);
    printf("Enter the second number: ");
    scanf("%lf", &num2);

    switch(operator) {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            if(num2 == 0) {
                printf("Error! Division by zero is not allowed.\n");
                exit(0);
            }
            result = num1 / num2;
            break;
        case '^':
            result = pow(num1, num2);
            break;
        case '%':
            if(num2 == 0) {
                printf("Error! Division by zero is not allowed.\n");
                exit(0);
            }
            result = fmod(num1, num2);
            break;
        default:
            printf("Error! Invalid operator.\n");
            exit(0);
    }

    printf("Result: %lf\n", result);

    return 0;
}