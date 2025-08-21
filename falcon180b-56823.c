//Falcon-180B DATASET v1.0 Category: Educational ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define global variables
double a, b, c, d;
double x1, x2;

// Function to calculate quadratic equation
double quadraticEquation(double x) {
    return ((a * x * x) + (b * x) + c);
}

// Function to find roots of quadratic equation
void findRoots() {
    double discriminant = pow(b, 2) - (4 * a * c);

    // Check if discriminant is negative
    if (discriminant < 0) {
        printf("Roots are imaginary\n");
    } else {
        x1 = (-b + sqrt(discriminant)) / (2 * a);
        x2 = (-b - sqrt(discriminant)) / (2 * a);

        printf("Roots are real and different\n");
        printf("Root 1 = %.2f\n", x1);
        printf("Root 2 = %.2f\n", x2);
    }
}

int main() {
    // Input coefficients of quadratic equation
    printf("Enter coefficients a, b, and c: ");
    scanf("%lf %lf %lf", &a, &b, &c);

    // Calculate discriminant
    double discriminant = pow(b, 2) - (4 * a * c);

    // Check if discriminant is negative
    if (discriminant < 0) {
        printf("Roots are imaginary\n");
    } else {
        x1 = (-b + sqrt(discriminant)) / (2 * a);
        x2 = (-b - sqrt(discriminant)) / (2 * a);

        printf("Roots are real and different\n");
        printf("Root 1 = %.2f\n", x1);
        printf("Root 2 = %.2f\n", x2);
    }

    return 0;
}