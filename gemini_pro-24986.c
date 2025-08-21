//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: random
#include <stdio.h>
#include <math.h>

int main() {
    printf("Welcome to the Scientific Calculator!\n");
    printf("Available operations:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Logarithm\n");
    printf("7. Trigonometric functions\n");
    printf("8. Inverse trigonometric functions\n");
    printf("9. Exit\n");

    int choice;
    float num1, num2, result;
    char op;

    while (1) {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                result = num1 + num2;
                printf("Result: %.2f\n", result);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                result = num1 - num2;
                printf("Result: %.2f\n", result);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                result = num1 * num2;
                printf("Result: %.2f\n", result);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                result = num1 / num2;
                printf("Result: %.2f\n", result);
                break;
            case 5:
                printf("Enter a base and an exponent: ");
                scanf("%f %f", &num1, &num2);
                result = pow(num1, num2);
                printf("Result: %.2f\n", result);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%f", &num1);
                result = log(num1);
                printf("Result: %.2f\n", result);
                break;
            case 7:
                printf("Enter an angle in degrees: ");
                scanf("%f", &num1);
                printf("Enter a trigonometric function (sin, cos, tan): ");
                scanf(" %c", &op);
                switch (op) {
                    case 's':
                        result = sin(num1 * M_PI / 180);
                        printf("Result: %.2f\n", result);
                        break;
                    case 'c':
                        result = cos(num1 * M_PI / 180);
                        printf("Result: %.2f\n", result);
                        break;
                    case 't':
                        result = tan(num1 * M_PI / 180);
                        printf("Result: %.2f\n", result);
                        break;
                    default:
                        printf("Invalid operation\n");
                        break;
                }
                break;
            case 8:
                printf("Enter an angle in degrees: ");
                scanf("%f", &num1);
                printf("Enter an inverse trigonometric function (asin, acos, atan): ");
                scanf(" %c", &op);
                switch (op) {
                    case 'a':
                        result = asin(num1) * 180 / M_PI;
                        printf("Result: %.2f\n", result);
                        break;
                    case 'c':
                        result = acos(num1) * 180 / M_PI;
                        printf("Result: %.2f\n", result);
                        break;
                    case 't':
                        result = atan(num1) * 180 / M_PI;
                        printf("Result: %.2f\n", result);
                        break;
                    default:
                        printf("Invalid operation\n");
                        break;
                }
                break;
            case 9:
                printf("Exiting the calculator\n");
                exit(0);
            default:
                printf("Invalid choice\n");
                break;
        }
    }

    return 0;
}