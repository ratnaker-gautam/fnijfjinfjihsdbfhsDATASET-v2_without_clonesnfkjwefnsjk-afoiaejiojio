//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <math.h>

int main() {
    printf("Welcome to the Scientific Calculator!\n");
    printf("Enter the operation you want to perform:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Logarithm\n");
    printf("7. Trigonometry\n");
    printf("8. Quit\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter two numbers:\n");
            double num1, num2;
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %lf\n", num1 + num2);
            break;
        case 2:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %lf\n", num1 - num2);
            break;
        case 3:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %lf\n", num1 * num2);
            break;
        case 4:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %lf\n", num1 / num2);
            break;
        case 5:
            printf("Enter a number and an exponent:\n");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %lf\n", pow(num1, num2));
            break;
        case 6:
            printf("Enter a number and a base:\n");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %lf\n", log(num1) / log(num2));
            break;
        case 7:
            printf("Enter an angle in degrees:\n");
            double angle;
            scanf("%lf", &angle);
            printf("Sine: %lf\n", sin(angle * M_PI / 180));
            printf("Cosine: %lf\n", cos(angle * M_PI / 180));
            printf("Tangent: %lf\n", tan(angle * M_PI / 180));
            break;
        case 8:
            printf("Goodbye!\n");
            return 0;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}