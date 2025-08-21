//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n=== Surprising Scientific Calculator ===\n");
    printf("Choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sin\n");
    printf("8. Cos\n");
    printf("9. Tan\n");
    printf("0. Exit\n");
    printf("=======================================\n");
}

int main() {
    int choice;
    double num1, num2, result;

    while(1) {
        displayMenu();
        printf("Enter your choice (0-9): ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting... Thank you for using the Surprising Calculator! 🎉\n");
            break;
        }

        switch(choice) {
            case 1:
                printf("Enter two numbers to add: ");
                scanf("%lf %lf", &num1, &num2);
                result = num1 + num2;
                printf("Surprisingly, the result is: %.2lf\n", result);
                break;

            case 2:
                printf("Enter two numbers to subtract: ");
                scanf("%lf %lf", &num1, &num2);
                result = num1 - num2;
                printf("Who would have thought? The result is: %.2lf\n", result);
                break;

            case 3:
                printf("Enter two numbers to multiply: ");
                scanf("%lf %lf", &num1, &num2);
                result = num1 * num2;
                printf("Wow! The multiplication gives us: %.2lf\n", result);
                break;

            case 4:
                printf("Enter two numbers to divide: ");
                scanf("%lf %lf", &num1, &num2);
                if (num2 != 0) {
                    result = num1 / num2;
                    printf("Ta-da! The division results in: %.2lf\n", result);
                } else {
                    printf("Oops! Division by zero isn't allowed. 😱\n");
                }
                break;

            case 5:
                printf("Enter base and exponent for power: ");
                scanf("%lf %lf", &num1, &num2);
                result = pow(num1, num2);
                printf("Believe it or not, %(lf)^%.2lf = %.2lf\n", num1, num2, result);
                break;

            case 6:
                printf("Enter a number to find its square root: ");
                scanf("%lf", &num1);
                if (num1 >= 0) {
                    result = sqrt(num1);
                    printf("Surprisingly, the square root is: %.2lf\n", result);
                } else {
                    printf("Oh no! Negative numbers do not have real square roots. 😟\n");
                }
                break;

            case 7:
                printf("Enter an angle in degrees for Sin: ");
                scanf("%lf", &num1);
                result = sin(num1 * (M_PI / 180));
                printf("Isn't it surprising? Sin(%.2lf) = %.2lf\n", num1, result);
                break;

            case 8:
                printf("Enter an angle in degrees for Cos: ");
                scanf("%lf", &num1);
                result = cos(num1 * (M_PI / 180));
                printf("Oh wow! Cos(%.2lf) = %.2lf\n", num1, result);
                break;

            case 9:
                printf("Enter an angle in degrees for Tan: ");
                scanf("%lf", &num1);
                result = tan(num1 * (M_PI / 180));
                printf("Surprisingly magnificent! Tan(%.2lf) = %.2lf\n", num1, result);
                break;

            default:
                printf("Hmm, that's not a valid choice! 😨\n");
        }
    }

    return 0;
}