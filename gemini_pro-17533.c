//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scalable
#include <stdio.h>
#include <math.h>

int main() {
    int choice;
    double num1, num2, result;

    printf("Enter your choice:\n1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Power\n6. Square root\n7. Logarithm\n8. Trigonometry\n9. Exit\n");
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
            printf("Enter a number and its power: ");
            scanf("%lf %lf", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;
        case 6:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            if (num1 < 0) {
                printf("Error: Square root of a negative number is not defined\n");
            } else {
                result = sqrt(num1);
                printf("Result: %lf\n", result);
            }
            break;
        case 7:
            printf("Enter a number and its base: ");
            scanf("%lf %lf", &num1, &num2);
            if (num2 <= 0 || num2 == 1) {
                printf("Error: Invalid base\n");
            } else {
                result = log(num1) / log(num2);
                printf("Result: %lf\n", result);
            }
            break;
        case 8:
            int choice2;
            printf("Enter your choice:\n1. Sine\n2. Cosine\n3. Tangent\n");
            scanf("%d", &choice2);
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            num1 = num1 * M_PI / 180;
            switch (choice2) {
                case 1:
                    result = sin(num1);
                    printf("Result: %lf\n", result);
                    break;
                case 2:
                    result = cos(num1);
                    printf("Result: %lf\n", result);
                    break;
                case 3:
                    result = tan(num1);
                    printf("Result: %lf\n", result);
                    break;
                default:
                    printf("Error: Invalid choice\n");
                    break;
            }
            break;
        case 9:
            printf("Exiting program...\n");
            break;
        default:
            printf("Error: Invalid choice\n");
            break;
    }

    return 0;
}