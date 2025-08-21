//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 5
#define HEIGHT 3

typedef struct {
    int data[WIDTH][HEIGHT];
    int x, y;
} matrix;

void print_matrix(matrix m) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%3d ", m.data[j][i]);
        }
        printf("\n");
    }
    printf("\n");
}

matrix multiply(matrix a, matrix b) {
    int i, j, k;
    matrix c = {{0}};

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            c.x = i;
            c.y = j;
            for (k = 0; k < HEIGHT; k++) {
                c.data[j][i] += a.data[j][k] * b.data[k][i];
            }
        }
    }

    return c;
}

matrix random_matrix() {
    int i, j;
    matrix m = {{0}};

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            m.data[j][i] = rand() % 10 + 1;
        }
    }

    m.x = 0;
    m.y = 0;

    return m;
}

int main() {
    srand(time(NULL));
    matrix a, b, c;

    a = random_matrix();
    b = random_matrix();

    printf("Matrix A:\n");
    print_matrix(a);

    printf("Matrix B:\n");
    print_matrix(b);

    c = multiply(a, b);

    printf("Product of Matrix A and Matrix B:\n");
    print_matrix(c);

    return 0;
}