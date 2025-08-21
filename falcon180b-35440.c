//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int choice;
    double num1, num2, result;
    char op;

    printf("Enter 1 for Addition\n");
    printf("Enter 2 for Subtraction\n");
    printf("Enter 3 for Multiplication\n");
    printf("Enter 4 for Division\n");
    printf("Enter 5 for Square root\n");
    printf("Enter 6 for Power\n");
    printf("Enter 7 for Factorial\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 + num2;
            printf("%.2lf + %.2lf = %.2lf\n", num1, num2, result);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 - num2;
            printf("%.2lf - %.2lf = %.2lf\n", num1, num2, result);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 * num2;
            printf("%.2lf * %.2lf = %.2lf\n", num1, num2, result);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            if(num2 == 0) {
                printf("Cannot divide by zero!\n");
            } else {
                result = num1 / num2;
                printf("%.2lf / %.2lf = %.2lf\n", num1, num2, result);
            }
            break;
        case 5:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = sqrt(num1);
            printf("Square root of %.2lf = %.2lf\n", num1, result);
            break;
        case 6:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = pow(num1, num2);
            printf("%.2lf raised to the power of %.2lf = %.2lf\n", num1, num2, result);
            break;
        case 7:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = tgamma(num1 + 1);
            printf("Factorial of %.2lf = %.2lf\n", num1, result);
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}