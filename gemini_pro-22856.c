//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int n;          // Number of coefficients
    double *coeff;  // Coefficients
} polynomial;

// Creates a new polynomial
polynomial *new_polynomial(int n) {
    polynomial *p = (polynomial *) malloc(sizeof(polynomial));
    if (p == NULL) {
        return NULL;
    }
    p->n = n;
    p->coeff = (double *) malloc(n * sizeof(double));
    if (p->coeff == NULL) {
        free(p);
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        p->coeff[i] = 0.0;
    }
    return p;
}

// Frees the memory allocated for a polynomial
void free_polynomial(polynomial *p) {
    if (p == NULL) {
        return;
    }
    free(p->coeff);
    free(p);
}

// Evaluates a polynomial at a given value of x
double evaluate_polynomial(polynomial *p, double x) {
    if (p == NULL) {
        return NAN;
    }
    double sum = 0.0;
    for (int i = 0; i < p->n; i++) {
        sum += p->coeff[i] * pow(x, i);
    }
    return sum;
}

// Prints a polynomial
void print_polynomial(polynomial *p) {
    if (p == NULL) {
        return;
    }
    for (int i = 0; i < p->n; i++) {
        printf("%g", p->coeff[i]);
        if (i < p->n - 1) {
            printf(" + ");
        }
    }
    printf("\n");
}

int main() {
    // Create a polynomial
    polynomial *p = new_polynomial(3);
    if (p == NULL) {
        printf("Error: could not create polynomial\n");
        return 1;
    }

    // Set the coefficients of the polynomial
    p->coeff[0] = 1.0;
    p->coeff[1] = 2.0;
    p->coeff[2] = 3.0;

    // Evaluate the polynomial at x = 2
    double result = evaluate_polynomial(p, 2.0);
    printf("The value of the polynomial at x = 2 is %g\n", result);

    // Print the polynomial
    print_polynomial(p);

    // Free the memory allocated for the polynomial
    free_polynomial(p);

    return 0;
}