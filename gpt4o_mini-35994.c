//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TERMS 1000

typedef struct {
    double coefficient;
    int exponent;
} Term;

typedef struct {
    Term *terms;
    int size;
} Polynomial;

// Function prototypes
Polynomial* create_polynomial(int size);
void free_polynomial(Polynomial *poly);
void input_polynomial(Polynomial *poly);
void print_polynomial(const Polynomial *poly);
Polynomial* add_polynomials(const Polynomial *poly1, const Polynomial *poly2);
Polynomial* multiply_polynomials(const Polynomial *poly1, const Polynomial *poly2);
double evaluate_polynomial(const Polynomial *poly, double x);


int main() {
    int num_terms1, num_terms2;
    printf("Enter the number of terms in the first polynomial: ");
    scanf("%d", &num_terms1);

    Polynomial *poly1 = create_polynomial(num_terms1);
    input_polynomial(poly1);
    print_polynomial(poly1);

    printf("Enter the number of terms in the second polynomial: ");
    scanf("%d", &num_terms2);

    Polynomial *poly2 = create_polynomial(num_terms2);
    input_polynomial(poly2);
    print_polynomial(poly2);

    Polynomial *sum_poly = add_polynomials(poly1, poly2);
    printf("Sum of Polynomials:\n");
    print_polynomial(sum_poly);

    Polynomial *product_poly = multiply_polynomials(poly1, poly2);
    printf("Product of Polynomials:\n");
    print_polynomial(product_poly);

    double x;
    printf("Enter a value for x to evaluate the first polynomial: ");
    scanf("%lf", &x);
    printf("Value of first polynomial at x=%.2lf: %.2lf\n", x, evaluate_polynomial(poly1, x));

    printf("Value of second polynomial at x=%.2lf: %.2lf\n", x, evaluate_polynomial(poly2, x));

    // Free allocated memory
    free_polynomial(poly1);
    free_polynomial(poly2);
    free_polynomial(sum_poly);
    free_polynomial(product_poly);

    return 0;
}

Polynomial* create_polynomial(int size) {
    Polynomial *poly = malloc(sizeof(Polynomial));
    if (!poly) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    poly->terms = malloc(size * sizeof(Term));
    if (!poly->terms) {
        free(poly);
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    poly->size = size;
    return poly;
}

void free_polynomial(Polynomial *poly) {
    if (poly) {
        free(poly->terms);
        free(poly);
    }
}

void input_polynomial(Polynomial *poly) {
    for (int i = 0; i < poly->size; i++) {
        printf("Enter coefficient and exponent for term %d: ", i + 1);
        scanf("%lf %d", &poly->terms[i].coefficient, &poly->terms[i].exponent);
    }
}

void print_polynomial(const Polynomial *poly) {
    for (int i = 0; i < poly->size; i++) {
        printf("%+.2lfx^%d ", poly->terms[i].coefficient, poly->terms[i].exponent);
    }
    printf("\n");
}

Polynomial* add_polynomials(const Polynomial *poly1, const Polynomial *poly2) {
    Polynomial *result = create_polynomial(MAX_TERMS);
    int i = 0, j = 0, k = 0;

    while (i < poly1->size && j < poly2->size) {
        if (poly1->terms[i].exponent > poly2->terms[j].exponent) {
            result->terms[k++] = poly1->terms[i++];
        } else if (poly1->terms[i].exponent < poly2->terms[j].exponent) {
            result->terms[k++] = poly2->terms[j++];
        } else {
            result->terms[k].coefficient = poly1->terms[i].coefficient + poly2->terms[j].coefficient;
            result->terms[k].exponent = poly1->terms[i].exponent;
            i++;
            j++;
            k++;
        }
    }

    while (i < poly1->size) {
        result->terms[k++] = poly1->terms[i++];
    }
    while (j < poly2->size) {
        result->terms[k++] = poly2->terms[j++];
    }

    result->size = k;
    return result;
}

Polynomial* multiply_polynomials(const Polynomial *poly1, const Polynomial *poly2) {
    Polynomial *result = create_polynomial(MAX_TERMS);
    for (int i = 0; i < poly1->size; i++) {
        for (int j = 0; j < poly2->size; j++) {
            double coeff = poly1->terms[i].coefficient * poly2->terms[j].coefficient;
            int exp = poly1->terms[i].exponent + poly2->terms[j].exponent;

            // Adding the coefficients of like terms
            int found = 0;
            for (int k = 0; k < result->size; k++) {
                if (result->terms[k].exponent == exp) {
                    result->terms[k].coefficient += coeff;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                result->terms[result->size].coefficient = coeff;
                result->terms[result->size].exponent = exp;
                result->size++;
            }
        }
    }
    return result;
}

double evaluate_polynomial(const Polynomial *poly, double x) {
    double result = 0.0;
    for (int i = 0; i < poly->size; i++) {
        result += poly->terms[i].coefficient * pow(x, poly->terms[i].exponent);
    }
    return result;
}