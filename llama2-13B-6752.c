//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 100

// Structure to store matrix data
typedef struct {
    int rows;
    int cols;
    double *data;
} Matrix;

// Function to create a matrix
Matrix create_matrix(int rows, int cols) {
    Matrix m;
    m.rows = rows;
    m.cols = cols;
    m.data = (double *)calloc(rows * cols, sizeof(double));
    return m;
}

// Function to multiply two matrices
Matrix multiply(Matrix a, Matrix b) {
    Matrix c;
    c.rows = a.rows * b.cols;
    c.cols = a.cols * b.rows;
    c.data = (double *)calloc(c.rows * c.cols, sizeof(double));
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            for (int k = 0; k < a.cols; k++) {
                c.data[i * c.cols + j * a.rows + k] = a.data[i * a.cols + k] * b.data[j * b.rows + k];
            }
        }
    }
    return c;
}

// Function to transpose a matrix
Matrix transpose(Matrix m) {
    Matrix t;
    t.rows = m.cols;
    t.cols = m.rows;
    t.data = (double *)calloc(t.rows * t.cols, sizeof(double));
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            t.data[i * t.cols + j] = m.data[j * m.rows + i];
        }
    }
    return t;
}

int main() {
    Matrix a = create_matrix(N, N);
    Matrix b = create_matrix(N, N);
    Matrix c = multiply(a, b);
    Matrix d = transpose(c);
    printf("a = \n");
    display_matrix(a);
    printf("b = \n");
    display_matrix(b);
    printf("c = \n");
    display_matrix(c);
    printf("d = \n");
    display_matrix(d);
    return 0;
}

// Function to display a matrix
void display_matrix(Matrix m) {
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            printf("%.2f ", m.data[i * m.cols + j]);
        }
        printf("\n");
    }
}