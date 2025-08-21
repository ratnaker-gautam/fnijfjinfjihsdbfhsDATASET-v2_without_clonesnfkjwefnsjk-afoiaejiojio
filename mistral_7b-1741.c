//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 10

typedef struct {
    double data[MAX_SIZE];
    int length;
} Vector;

void error_handler(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

Vector create_vector() {
    Vector v;
    v.length = 0;
    return v;
}

int add_element(Vector *v, double element) {
    if (v->length >= MAX_SIZE) {
        fprintf(stderr, "Vector is full.\n");
        return EXIT_FAILURE;
    }
    v->data[v->length] = element;
    v->length++;
    return EXIT_SUCCESS;
}

double sum(const Vector *v) {
    double sum = 0.0;
    for (size_t i = 0; i < v->length; i++) {
        sum += v->data[i];
    }
    return sum;
}

int main() {
    Vector v = create_vector();

    if (add_element(&v, sqrt(2.0)) != EXIT_SUCCESS) {
        error_handler("Failed to add element to vector.\n");
    }

    if (add_element(&v, pow(3.0, 0.5)) != EXIT_SUCCESS) {
        error_handler("Failed to add element to vector.\n");
    }

    if (add_element(&v, log10(10.0)) != EXIT_SUCCESS) {
        error_handler("Failed to add element to vector.\n");
    }

    double sum_elements = sum(&v);
    printf("Sum of elements in the vector: %.2lf\n", sum_elements);

    return EXIT_SUCCESS;
}