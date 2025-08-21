//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535897932384626

int main() {
    int choice, n;
    double x, y, result;

    // Menu options
    printf("Enter your choice:\n");
    printf("1. Basic arithmetic operations\n");
    printf("2. Trigonometric functions\n");
    printf("3. Logarithmic functions\n");
    printf("4. Exponential functions\n");
    printf("5. Power functions\n");
    printf("6. Random number generator\n");
    printf("7. Exit\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &x, &y);
            printf("Addition: %lf\n", x+y);
            printf("Subtraction: %lf\n", x-y);
            printf("Multiplication: %lf\n", x*y);
            printf("Division: %lf\n", x/y);
            break;
        case 2:
            printf("Enter an angle in degrees: ");
            scanf("%d", &n);
            result = sin(n*PI/180);
            printf("Sine of %d degrees is %lf\n", n, result);
            break;
        case 3:
            printf("Enter a number: ");
            scanf("%lf", &x);
            result = log(x);
            printf("Logarithm of %lf is %lf\n", x, result);
            break;
        case 4:
            printf("Enter a number: ");
            scanf("%lf", &x);
            result = exp(x);
            printf("Exponential of %lf is %lf\n", x, result);
            break;
        case 5:
            printf("Enter a number: ");
            scanf("%lf", &x);
            printf("Square of %lf is %lf\n", x, pow(x, 2));
            printf("Cube of %lf is %lf\n", x, pow(x, 3));
            break;
        case 6:
            srand(time(NULL));
            printf("Random number between 0 and 100 is %d\n", rand()%101);
            break;
        case 7:
            exit(0);
        default:
            printf("Invalid choice\n");
    }

    return 0;
}