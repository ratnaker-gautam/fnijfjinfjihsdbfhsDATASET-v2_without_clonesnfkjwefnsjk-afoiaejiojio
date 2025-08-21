//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MATRIX_SIZE 5

typedef struct {
    int rows;
    int cols;
    double** data;
} Matrix;

Matrix* create_matrix(int rows, int cols) {
    Matrix* m = malloc(sizeof(Matrix));
    m->rows = rows;
    m->cols = cols;
    m->data = malloc(rows * cols * sizeof(double));
    return m;
}

void fill_matrix(Matrix* m, double(*f)(double, double)) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            m->data[i][j] = f(i, j);
        }
    }
}

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

double root(double a, double b) {
    return pow(a, 1 / b);
}

int main() {
    srand(time(NULL));

    Matrix* m1 = create_matrix(MATRIX_SIZE, MATRIX_SIZE);
    fill_matrix(m1, add);

    Matrix* m2 = create_matrix(MATRIX_SIZE, MATRIX_SIZE);
    fill_matrix(m2, subtract);

    Matrix* m3 = create_matrix(MATRIX_SIZE, MATRIX_SIZE);
    fill_matrix(m3, multiply);

    Matrix* m4 = create_matrix(MATRIX_SIZE, MATRIX_SIZE);
    fill_matrix(m4, divide);

    Matrix* m5 = create_matrix(MATRIX_SIZE, MATRIX_SIZE);
    fill_matrix(m5, power);

    Matrix* m6 = create_matrix(MATRIX_SIZE, MATRIX_SIZE);
    fill_matrix(m6, root);

    printf("Matrix 1: \n");
    print_matrix(m1);

    printf("Matrix 2: \n");
    print_matrix(m2);

    printf("Matrix 3: \n");
    print_matrix(m3);

    printf("Matrix 4: \n");
    print_matrix(m4);

    printf("Matrix 5: \n");
    print_matrix(m5);

    printf("Matrix 6: \n");
    print_matrix(m6);

    free(m1->data);
    free(m1);
    free(m2->data);
    free(m2);
    free(m3->data);
    free(m3);
    free(m4->data);
    free(m4);
    free(m5->data);
    free(m5);
    free(m6->data);
    free(m6);

    return 0;
}

void print_matrix(Matrix* m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("%.2lf ", m->data[i][j]);
        }
        printf("\n");
    }
}