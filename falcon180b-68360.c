//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    char choice;
    double num1, num2, result = 0;
    printf("Enter choice of operation:\n");
    printf("1.Addition\n");
    printf("2.Subtraction\n");
    printf("3.Multiplication\n");
    printf("4.Division\n");
    printf("5.Square root\n");
    printf("6.Power\n");
    scanf("%c", &choice);
    switch(choice) {
        case '1':
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 + num2;
            printf("Result: %lf\n", result);
            break;
        case '2':
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 - num2;
            printf("Result: %lf\n", result);
            break;
        case '3':
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 * num2;
            printf("Result: %lf\n", result);
            break;
        case '4':
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            if(num2 == 0) {
                printf("Error! Division by zero is not allowed.\n");
            }
            else {
                result = num1 / num2;
                printf("Result: %lf\n", result);
            }
            break;
        case '5':
            printf("Enter a number:\n");
            scanf("%lf", &num1);
            if(num1 >= 0) {
                result = sqrt(num1);
                printf("Result: %lf\n", result);
            }
            else {
                printf("Error! Square root of negative number is not defined.\n");
            }
            break;
        case '6':
            printf("Enter base and exponent:\n");
            scanf("%lf %lf", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;
        default:
            printf("Invalid choice!\n");
    }
    return 0;
}