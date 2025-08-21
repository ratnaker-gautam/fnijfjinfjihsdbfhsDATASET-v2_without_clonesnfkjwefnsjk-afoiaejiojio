//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: creative
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\nWelcome to the Scientific Calculator!\n");
    printf("Choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Sine (in radians)\n");
    printf("8. Cosine (in radians)\n");
    printf("9. Tangent (in radians)\n");
    printf("0. Exit\n");
    printf("Your choice: ");
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }
        
        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = num1 + num2;
                printf("Result: %.2lf\n", result);
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = num1 - num2;
                printf("Result: %.2lf\n", result);
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = num1 * num2;
                printf("Result: %.2lf\n", result);
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                if (num2 != 0) {
                    result = num1 / num2;
                    printf("Result: %.2lf\n", result);
                } else {
                    printf("Error: Division by zero.\n");
                }
                break;

            case 5:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                if (num1 >= 0) {
                    result = sqrt(num1);
                    printf("Result: %.2lf\n", result);
                } else {
                    printf("Error: Cannot take square root of a negative number.\n");
                }
                break;

            case 6:
                printf("Enter the base and the exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = pow(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 7:
                printf("Enter an angle in radians: ");
                scanf("%lf", &num1);
                result = sin(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 8:
                printf("Enter an angle in radians: ");
                scanf("%lf", &num1);
                result = cos(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 9:
                printf("Enter an angle in radians: ");
                scanf("%lf", &num1);
                result = tan(num1);
                printf("Result: %.2lf\n", result);
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}