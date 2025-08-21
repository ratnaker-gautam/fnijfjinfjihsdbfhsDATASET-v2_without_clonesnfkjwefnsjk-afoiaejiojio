//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

int main() {
    // Declare variables
    int choice;
    double num1, num2, result;

    // Display the menu
    printf("Scientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Logarithm\n");
    printf("8. Trigonometry\n");
    printf("9. Exit\n");

    // Get the user's choice
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Perform the calculation
    switch (choice) {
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
            result = num1 / num2;
            printf("Result: %lf\n", result);
            break;
        case 5:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = sqrt(num1);
            printf("Result: %lf\n", result);
            break;
        case 6:
            printf("Enter a number and its power: ");
            scanf("%lf %lf", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;
        case 7:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = log(num1);
            printf("Result: %lf\n", result);
            break;
        case 8:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            printf("1. Sine\n");
            printf("2. Cosine\n");
            printf("3. Tangent\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);
            switch (choice) {
                case 1:
                    result = sin(num1 * M_PI / 180);
                    printf("Result: %lf\n", result);
                    break;
                case 2:
                    result = cos(num1 * M_PI / 180);
                    printf("Result: %lf\n", result);
                    break;
                case 3:
                    result = tan(num1 * M_PI / 180);
                    printf("Result: %lf\n", result);
                    break;
            }
            break;
        case 9:
            printf("Exiting the calculator...\n");
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}