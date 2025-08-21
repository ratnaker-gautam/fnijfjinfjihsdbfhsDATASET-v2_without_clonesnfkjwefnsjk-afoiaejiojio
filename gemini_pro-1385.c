//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int choice;
    double num1, num2, result;
    char op;

    printf("Calculator Menu:\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Modulo\n");
    printf("6. Power\n");
    printf("7. Square Root\n");
    printf("8. Logarithm\n");
    printf("9. Trigonometric Functions\n");
    printf("10. Quit\n");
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
                printf("Divisor cannot be zero\n");
            } else {
                result = num1 / num2;
                printf("Result: %lf\n", result);
            }
            break;
        case 5:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            if (num2 == 0) {
                printf("Divisor cannot be zero\n");
            } else {
                result = (int)num1 % (int)num2;
                printf("Result: %lf\n", result);
            }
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
            result = sqrt(num1);
            printf("Result: %lf\n", result);
            break;
        case 8:
            printf("Enter a number and its base: ");
            scanf("%lf %lf", &num1, &num2);
            result = log(num1) / log(num2);
            printf("Result: %lf\n", result);
            break;
        case 9:
            printf("Enter a number and an operation (sin, cos, tan): ");
            scanf("%lf %c", &num1, &op);
            switch (op) {
                case 'sin':
                    result = sin(num1);
                    printf("Result: %lf\n", result);
                    break;
                case 'cos':
                    result = cos(num1);
                    printf("Result: %lf\n", result);
                    break;
                case 'tan':
                    result = tan(num1);
                    printf("Result: %lf\n", result);
                    break;
                default:
                    printf("Invalid operation\n");
            }
            break;
        case 10:
            exit(0);
        default:
            printf("Invalid choice\n");
    }

    return 0;
}