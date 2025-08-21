//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: retro
#include <stdio.h>
#include <math.h>

int main() {
    int choice;
    double num1, num2, result;

    printf("Welcome to the Retro Math Calculator!\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square root\n");
    printf("6. Power\n");
    printf("7. Absolute value\n");
    printf("8. Exit\n");

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 + num2;
            printf("Result: %lf\n", result);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 - num2;
            printf("Result: %lf\n", result);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 * num2;
            printf("Result: %lf\n", result);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            if(num2 == 0) {
                printf("Error: Division by zero\n");
            } else {
                result = num1 / num2;
                printf("Result: %lf\n", result);
            }
            break;
        case 5:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            if(num1 < 0) {
                printf("Error: Negative number\n");
            } else {
                result = sqrt(num1);
                printf("Result: %lf\n", result);
            }
            break;
        case 6:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;
        case 7:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = fabs(num1);
            printf("Result: %lf\n", result);
            break;
        case 8:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}