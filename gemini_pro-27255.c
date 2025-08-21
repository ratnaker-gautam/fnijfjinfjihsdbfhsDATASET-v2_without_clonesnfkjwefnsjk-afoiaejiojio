//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    
    char input[100];
    double num1, num2;
    int choice;

    printf("Welcome to the happiest scientific calculator ever!\n");

    while (1) {

        printf("\nWhat would you like to do today?\n");
        printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Power\n6. Square Root\n7. Sine\n8. Cosine\n9. Tangent\n10. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("The sum of %.2lf and %.2lf is %.2lf.\n", num1, num2, num1 + num2);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("The difference of %.2lf and %.2lf is %.2lf.\n", num1, num2, num1 - num2);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("The product of %.2lf and %.2lf is %.2lf.\n", num1, num2, num1 * num2);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                if (num2 == 0) {
                    printf("Division by zero is undefined.\n");
                } else {
                    printf("The quotient of %.2lf and %.2lf is %.2lf.\n", num1, num2, num1 / num2);
                }
                break;
            case 5:
                printf("Enter a number and a power: ");
                scanf("%lf %lf", &num1, &num2);
                printf("%.2lf raised to the power of %.2lf is %.2lf.\n", num1, num2, pow(num1, num2));
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                if (num1 < 0) {
                    printf("Square root of negative numbers is undefined.\n");
                } else {
                    printf("The square root of %.2lf is %.2lf.\n", num1, sqrt(num1));
                }
                break;
            case 7:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                printf("The sine of %.2lf degrees is %.2lf.\n", num1, sin(num1 * M_PI / 180));
                break;
            case 8:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                printf("The cosine of %.2lf degrees is %.2lf.\n", num1, cos(num1 * M_PI / 180));
                break;
            case 9:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                printf("The tangent of %.2lf degrees is %.2lf.\n", num1, tan(num1 * M_PI / 180));
                break;
            case 10:
                printf("Goodbye! Have a happy day!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}