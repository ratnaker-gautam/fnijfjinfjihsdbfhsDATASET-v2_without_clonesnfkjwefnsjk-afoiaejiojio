//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: authentic
#include <stdio.h>
#include <math.h>

// Function to calculate the factorial of a number
unsigned long long factorial(int n) {
    if (n == 0 || n == 1) return 1;
    unsigned long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Function to calculate nCr
unsigned long long nCr(int n, int r) {
    if (r > n) return 0;
    return factorial(n) / (factorial(r) * factorial(n - r));
}

// Function to calculate the sum of the first n terms of the arithmetic series
int arithmetic_sum(int a, int d, int n) {
    return (n / 2) * (2 * a + (n - 1) * d);
}

// Function to calculate the sum of the first n terms of the geometric series
double geometric_sum(double a, double r, int n) {
    if (r == 1.0) return a * n;
    return a * (1 - pow(r, n)) / (1 - r);
}

// Function to find the roots of a quadratic equation Ax^2 + Bx + C = 0
void quadratic_roots(double A, double B, double C) {
    double discriminant = B * B - 4 * A * C;
    if (discriminant > 0) {
        double root1 = (-B + sqrt(discriminant)) / (2 * A);
        double root2 = (-B - sqrt(discriminant)) / (2 * A);
        printf("Roots are real and different.\n");
        printf("Root 1 = %.2lf\n", root1);
        printf("Root 2 = %.2lf\n", root2);
    } else if (discriminant == 0) {
        double root = -B / (2 * A);
        printf("Roots are real and same.\n");
        printf("Root = %.2lf\n", root);
    } else {
        printf("Roots are complex and different.\n");
        double realPart = -B / (2 * A);
        double imaginaryPart = sqrt(-discriminant) / (2 * A);
        printf("Root 1 = %.2lf + %.2lfi\n", realPart, imaginaryPart);
        printf("Root 2 = %.2lf - %.2lfi\n", realPart, imaginaryPart);
    }
}

int main() {
    int choice, n, r, a, d, terms;
    double A, B, C, firstTerm, commonRatio;

    printf("Select a mathematical operation:\n");
    printf("1. Calculate nCr\n");
    printf("2. Sum of Arithmetic Series\n");
    printf("3. Sum of Geometric Series\n");
    printf("4. Solve Quadratic Equation\n");
    printf("5. Exit\n");

    while (1) {
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter n and r for nCr: ");
                scanf("%d %d", &n, &r);
                printf("nCr(%d, %d) = %llu\n", n, r, nCr(n, r));
                break;

            case 2:
                printf("Enter the first term (a), common difference (d), and number of terms (n): ");
                scanf("%d %d %d", &a, &d, &terms);
                printf("Sum of first %d terms = %d\n", terms, arithmetic_sum(a, d, terms));
                break;

            case 3:
                printf("Enter the first term (a), common ratio (r), and number of terms (n): ");
                scanf("%lf %lf %d", &firstTerm, &commonRatio, &terms);
                printf("Sum of first %d terms = %.2lf\n", terms, geometric_sum(firstTerm, commonRatio, terms));
                break;

            case 4:
                printf("Enter coefficients A, B, C of the quadratic equation (Ax^2 + Bx + C = 0): ");
                scanf("%lf %lf %lf", &A, &B, &C);
                quadratic_roots(A, B, C);
                break;

            case 5:
                printf("Exiting the program.\n");
                return 0;

            default:
                printf("Invalid choice! Please select between 1-5.\n");
        }
        printf("\n");
    }

    return 0;
}