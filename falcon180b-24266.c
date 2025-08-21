//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    char input[100];
    double num1, num2, result;
    int choice;

    printf("Welcome to the Post-Apocalyptic Scientific Calculator!\n");
    while(1) {
        printf("Enter your choice:\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Square Root\n");
        printf("6. Power\n");
        printf("7. Logarithm\n");
        printf("8. Trigonometric Functions\n");
        printf("9. Exit\n");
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
                if(num1 < 0) {
                    printf("Error: Negative number\n");
                } else {
                    result = log(num1);
                    printf("Result: %lf\n", result);
                }
                break;

            case 8:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                result = sin(num1 * M_PI / 180);
                printf("Result: %lf\n", result);
                break;

            case 9:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}