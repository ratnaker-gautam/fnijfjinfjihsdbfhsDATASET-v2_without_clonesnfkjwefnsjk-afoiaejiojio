//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_DEGREE 5
#define MAX_COEFFICIENT 10

// Function prototypes
void generatePolynomial(int degree, double coefficients[]);
double evaluatePolynomial(double coefficients[], int degree, double x);
double evaluateDerivative(double coefficients[], int degree, double x);
void findRoot(double coefficients[], int degree);

int main() {
    srand(time(NULL));
    int degree;

    printf("Welcome to the Polynomial Root Finder!\n");
    printf("Please enter the degree of the polynomial (max %d): ", MAX_DEGREE);
    scanf("%d", &degree);

    if (degree < 1 || degree > MAX_DEGREE) {
        printf("Degree must be between 1 and %d. Exiting program.\n", MAX_DEGREE);
        return 1;
    }

    double coefficients[MAX_DEGREE + 1];
    generatePolynomial(degree, coefficients);
    
    printf("\nYour generated polynomial is:\n");
    for (int i = degree; i >= 0; i--) {
        printf("%+.2fx^%d ", coefficients[i], i);
    }
    printf("= 0\n\n");

    findRoot(coefficients, degree);
    return 0;
}

void generatePolynomial(int degree, double coefficients[]) {
    for (int i = 0; i <= degree; i++) {
        coefficients[i] = (double)(rand() % (2 * MAX_COEFFICIENT + 1)) - MAX_COEFFICIENT; // Random coefficient between -10 and +10
    }
}

double evaluatePolynomial(double coefficients[], int degree, double x) {
    double result = 0.0;
    for (int i = degree; i >= 0; i--) {
        result += coefficients[i] * pow(x, i);
    }
    return result;
}

double evaluateDerivative(double coefficients[], int degree, double x) {
    double result = 0.0;
    for (int i = degree; i > 0; i--) {
        result += i * coefficients[i] * pow(x, i - 1);
    }
    return result;
}

void findRoot(double coefficients[], int degree) {
    double initialGuess = (rand() % (2 * MAX_COEFFICIENT + 1)) - MAX_COEFFICIENT; // Random starting point
    double tolerance = 0.0001;
    double x0 = initialGuess;
    double x1;

    printf("Using initial guess: x0 = %.2f\n", x0);

    for (int iteration = 0; iteration < 100; iteration++) {
        double fx0 = evaluatePolynomial(coefficients, degree, x0);
        double fpx0 = evaluateDerivative(coefficients, degree, x0);
        
        if (fabs(fpx0) < tolerance) {
            printf("Derivative too small; no convergence. Stopping iteration.\n");
            return;
        }

        x1 = x0 - fx0 / fpx0;

        printf("Iteration %d: x0 = %.5f, f(x0) = %.5f, f'(x0) = %.5f, x1 = %.5f\n", 
                iteration + 1, x0, fx0, fpx0, x1);

        // Check for convergence
        if (fabs(x1 - x0) < tolerance) {
            printf("Converged to root: x = %.5f\n", x1);
            return;
        }
        
        x0 = x1; // Prepare for next iteration
    }
    printf("Did not converge within the iteration limit.\n");
}