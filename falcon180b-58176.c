//Falcon-180B DATASET v1.0 Category: Educational ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VARIABLES 10
#define MAX_TERMS 100

typedef struct {
    char name[10];
    double coefficient;
    int degree;
} PolynomialTerm;

typedef struct {
    int num_terms;
    PolynomialTerm terms[MAX_TERMS];
} Polynomial;

void add_term(Polynomial *poly, char *name, double coefficient, int degree) {
    if (poly->num_terms >= MAX_TERMS) {
        printf("Error: Maximum number of terms reached.\n");
        exit(1);
    }
    strcpy(poly->terms[poly->num_terms].name, name);
    poly->terms[poly->num_terms].coefficient = coefficient;
    poly->terms[poly->num_terms].degree = degree;
    poly->num_terms++;
}

void print_polynomial(Polynomial *poly) {
    for (int i = 0; i < poly->num_terms; i++) {
        printf("%s %.2f ", poly->terms[i].name, poly->terms[i].coefficient);
        if (poly->terms[i].degree!= 1) {
            printf("%d ", poly->terms[i].degree);
        }
    }
    printf("\n");
}

void evaluate_polynomial(Polynomial *poly, double x, double *result) {
    *result = 0.0;
    for (int i = 0; i < poly->num_terms; i++) {
        *result += poly->terms[i].coefficient * pow(x, poly->terms[i].degree);
    }
}

int main() {
    Polynomial poly1, poly2;
    double x, result;

    // Add terms to polynomial 1
    add_term(&poly1, "x", 1.0, 1);
    add_term(&poly1, "y", 2.0, 1);
    add_term(&poly1, "z", 3.0, 2);

    // Add terms to polynomial 2
    add_term(&poly2, "x", 4.0, 1);
    add_term(&poly2, "y", 5.0, 1);
    add_term(&poly2, "z", 6.0, 2);

    // Print polynomials
    printf("Polynomial 1:\n");
    print_polynomial(&poly1);
    printf("Polynomial 2:\n");
    print_polynomial(&poly2);

    // Evaluate polynomials at x = 2.0
    evaluate_polynomial(&poly1, 2.0, &result);
    printf("Polynomial 1 at x = 2.0: %.2f\n", result);
    evaluate_polynomial(&poly2, 2.0, &result);
    printf("Polynomial 2 at x = 2.0: %.2f\n", result);

    return 0;
}