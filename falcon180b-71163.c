//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: complex
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double x, y, z;
    int choice;

    printf("Welcome to the Math Exercise Program!\n");
    printf("Please choose an exercise:\n");
    printf("1. Basic Arithmetic\n");
    printf("2. Trigonometric Functions\n");
    printf("3. Logarithmic Functions\n");
    printf("4. Exponential Functions\n");
    printf("5. Power Functions\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &x, &y);
            printf("%.2lf + %.2lf = %.2lf\n", x, y, x + y);
            printf("%.2lf - %.2lf = %.2lf\n", x, y, x - y);
            printf("%.2lf * %.2lf = %.2lf\n", x, y, x * y);
            printf("%.2lf / %.2lf = %.2lf\n", x, y, x / y);
            break;
        case 2:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &x);
            printf("sin(%.2lf) = %.2lf\n", x, sin(x * PI / 180));
            printf("cos(%.2lf) = %.2lf\n", x, cos(x * PI / 180));
            printf("tan(%.2lf) = %.2lf\n", x, tan(x * PI / 180));
            break;
        case 3:
            printf("Enter a number: ");
            scanf("%lf", &x);
            printf("log10(%.2lf) = %.2lf\n", x, log10(x));
            printf("log(%.2lf) = %.2lf\n", x, log(x));
            break;
        case 4:
            printf("Enter a number: ");
            scanf("%lf", &x);
            printf("exp(%.2lf) = %.2lf\n", x, exp(x));
            break;
        case 5:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &x, &y);
            printf("%.2lf^%.2lf = %.2lf\n", x, y, pow(x, y));
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}