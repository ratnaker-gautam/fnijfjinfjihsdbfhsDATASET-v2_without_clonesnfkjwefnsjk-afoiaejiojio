//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

int main() {
    int n;
    double real, imaginary;
    complex double* roots = malloc(sizeof(complex double) * 3);
    complex double* coefficients;
    double discriminant;
    printf("Enter the degree of the polynomial: ");
    scanf("%d", &n);
    printf("Enter the coefficients of the polynomial in descending order of degree:\n");
    for (int i = 0; i <= n; i++) {
        scanf("%lf", &coefficients[i]);
    }
    printf("Enter the right-hand side of the equation:\n");
    scanf("%lf", &real);
    printf("Enter the imaginary part of the right-hand side of the equation:\n");
    scanf("%lf", &imaginary);
    for (int i = 0; i <= n; i++) {
        roots[i] = coefficients[i] + (i == 0? real : 0) + I*imaginary;
    }
    for (int i = 0; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            complex double temp = roots[j];
            roots[j] = roots[i];
            roots[i] = temp;
        }
    }
    for (int i = 0; i <= n; i++) {
        double factor = roots[i];
        for (int j = 0; j <= n; j++) {
            if (j!= i) {
                roots[j] -= factor;
            }
        }
        coefficients[i] = roots[i];
    }
    discriminant = coefficients[0]*coefficients[0] + coefficients[1]*coefficients[1] + coefficients[2]*coefficients[2];
    if (discriminant < 0) {
        printf("The polynomial has no real roots.\n");
    } else {
        double a = -coefficients[1]/coefficients[0];
        double b = -coefficients[2]/coefficients[0];
        double c = -discriminant/coefficients[0];
        printf("The roots of the polynomial are:\n");
        for (int i = 0; i <= n; i++) {
            double realPart = -b + sqrt(b*b - 4*a*c)/2;
            double imaginaryPart = -a;
            printf("%.2lf + i%.2lf\n", realPart, imaginaryPart);
        }
    }
    free(roots);
    return 0;
}