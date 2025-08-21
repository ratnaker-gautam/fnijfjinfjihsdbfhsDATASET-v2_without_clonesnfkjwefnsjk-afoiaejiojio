//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    char input[100];
    double num1, num2, result;
    int choice;

    printf("Welcome to the Scientific Calculator!\n");

    while(1) {
        printf("\nEnter your choice:\n");
        printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Square root\n6. Power\n7. Factorial\n8. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                result = num1 + num2;
                printf("Result: %lf\n", result);
                break;

            case 2:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                result = num1 - num2;
                printf("Result: %lf\n", result);
                break;

            case 3:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                result = num1 * num2;
                printf("Result: %lf\n", result);
                break;

            case 4:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                if(num2 == 0) {
                    printf("Error: Division by zero\n");
                } else {
                    result = num1 / num2;
                    printf("Result: %lf\n", result);
                }
                break;

            case 5:
                printf("Enter a number:\n");
                scanf("%lf", &num1);
                if(num1 >= 0) {
                    result = sqrt(num1);
                    printf("Result: %lf\n", result);
                } else {
                    printf("Error: Square root of negative number\n");
                }
                break;

            case 6:
                printf("Enter two numbers:\n");
                scanf("%lf %lf", &num1, &num2);
                result = pow(num1, num2);
                printf("Result: %lf\n", result);
                break;

            case 7:
                printf("Enter a number:\n");
                scanf("%lf", &num1);
                if(num1 >= 0) {
                    result = tgamma(num1+1);
                    printf("Result: %lf\n", result);
                } else {
                    printf("Error: Factorial of negative number\n");
                }
                break;

            case 8:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}