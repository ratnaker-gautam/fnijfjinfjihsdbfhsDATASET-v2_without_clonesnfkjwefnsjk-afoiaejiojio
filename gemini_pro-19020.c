//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int choice;
    double num1, num2, result;

    printf("Scientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Logarithm\n");
    printf("7. Trigonometric Functions\n");
    printf("8. Hyperbolic Functions\n");
    printf("9. Exit\n");

    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);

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
                if (num2 == 0) {
                    printf("Error: Division by zero\n");
                } else {
                    result = num1 / num2;
                    printf("Result: %lf\n", result);
                }
                break;

            case 5:
                printf("Enter a base and an exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = pow(num1, num2);
                printf("Result: %lf\n", result);
                break;

            case 6:
                printf("Enter a number and a base: ");
                scanf("%lf %lf", &num1, &num2);
                result = log(num1) / log(num2);
                printf("Result: %lf\n", result);
                break;

            case 7:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                printf("1. Sine\n");
                printf("2. Cosine\n");
                printf("3. Tangent\n");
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
                    default:
                        printf("Invalid choice\n");
                        break;
                }
                break;

            case 8:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("1. Sinh\n");
                printf("2. Cosh\n");
                printf("3. Tanh\n");
                scanf("%d", &choice);
                switch (choice) {
                    case 1:
                        result = sinh(num1);
                        printf("Result: %lf\n", result);
                        break;
                    case 2:
                        result = cosh(num1);
                        printf("Result: %lf\n", result);
                        break;
                    case 3:
                        result = tanh(num1);
                        printf("Result: %lf\n", result);
                        break;
                    default:
                        printf("Invalid choice\n");
                        break;
                }
                break;

            case 9:
                exit(0);

            default:
                printf("Invalid choice\n");
                break;
        }
    }

    return 0;
}