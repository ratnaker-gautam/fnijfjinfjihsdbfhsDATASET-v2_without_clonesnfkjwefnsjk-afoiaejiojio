//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Alan Turing
#include <stdio.h>
#include <math.h>

int main() {
    printf("Scientific Calculator\n");
    printf("--------------------\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square Root\n");
    printf("7. Trigonometry\n");
    printf("8. Logarithms\n");
    printf("9. Quit\n");
    printf("--------------------\n");
    printf("Enter your choice: ");
    int choice;
    scanf("%d", &choice);
    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            double num1, num2;
            scanf("%lf %lf", &num1, &num2);
            printf("The sum is: %lf\n", num1 + num2);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("The difference is: %lf\n", num1 - num2);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("The product is: %lf\n", num1 * num2);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("The quotient is: %lf\n", num1 / num2);
            break;
        case 5:
            printf("Enter a number and an exponent: ");
            double base, exponent;
            scanf("%lf %lf", &base, &exponent);
            printf("The result is: %lf\n", pow(base, exponent));
            break;
        case 6:
            printf("Enter a number: ");
            double number;
            scanf("%lf", &number);
            printf("The square root is: %lf\n", sqrt(number));
            break;
        case 7:
            printf("Enter an angle in degrees: ");
            double angle;
            scanf("%lf", &angle);
            printf("The sine is: %lf\n", sin(angle * M_PI / 180));
            printf("The cosine is: %lf\n", cos(angle * M_PI / 180));
            printf("The tangent is: %lf\n", tan(angle * M_PI / 180));
            break;
        case 8:
            printf("Enter a number and a base: ");
            double n, b;
            scanf("%lf %lf", &n, &b);
            printf("The logarithm is: %lf\n", log(n) / log(b));
            break;
        case 9:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice!\n");
    }
    return 0;
}