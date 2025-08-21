//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a function to calculate the square root of a number
double square_root(double x) {
    if (x < 0) {
        printf("Error: Cannot calculate square root of negative number.\n");
        exit(1);
    }
    return sqrt(x);
}

// Define a function to calculate the factorial of a number
int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Define a function to calculate the power of a number
double power(double base, double exponent) {
    if (exponent == 0) {
        return 1;
    } else if (exponent < 0) {
        printf("Error: Cannot calculate negative power.\n");
        exit(1);
    }
    return pow(base, exponent);
}

int main() {
    double x;
    int n;

    // Prompt the user to enter a number
    printf("Enter a number: ");
    scanf("%lf", &x);

    // Calculate the square root of the number
    printf("Square root of %lf is %lf\n", x, square_root(x));

    // Prompt the user to enter a number
    printf("Enter a number: ");
    scanf("%d", &n);

    // Calculate the factorial of the number
    printf("Factorial of %d is %d\n", n, factorial(n));

    // Prompt the user to enter a number
    printf("Enter a number: ");
    scanf("%lf", &x);

    // Calculate the power of the number
    printf("Power of %lf to the power of %lf is %lf\n", x, x, power(x, x));

    return 0;
}