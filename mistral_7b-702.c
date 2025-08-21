//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 3
#define M 3

typedef struct {
    double x[N];
    double y[M];
} Point;

void multiply_matrices(double a[N][M], double b[M][N], double c[N][N]) {
    int i, j, k;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            c[i][j] = 0;
            for (k = 0; k < M; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void print_matrix(double a[N][M]) {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%.2f ", a[i][j]);
        }
        printf("\n");
    }
}

Point random_point() {
    Point p;

    for (int i = 0; i < N; i++) {
        p.x[i] = rand() / (double)RAND_MAX * 10;
    }

    for (int i = 0; i < M; i++) {
        p.y[i] = rand() / (double)RAND_MAX * 10;
    }

    return p;
}

int main() {
    double A[N][M], B[M][N], C[N][N];
    Point p1, p2;

    srand(time(NULL));

    printf("Enter matrix A:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            scanf("%lf", &A[i][j]);
        }
    }

    printf("Enter matrix B:\n");
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            scanf("%lf", &B[i][j]);
        }
    }

    multiply_matrices(A, B, C);

    printf("\nMatrix A:\n");
    print_matrix(A);

    printf("\nMatrix B:\n");
    print_matrix(B);

    printf("\nProduct of matrix A and B:\n");
    print_matrix(C);

    p1 = random_point();
    printf("\nRandom point P1: ");
    print_point(&p1);

    p2 = random_point();
    printf("\nRandom point P2: ");
    print_point(&p2);

    double distance = sqrt(pow(p1.x[0] - p2.x[0], 2) + pow(p1.x[1] - p2.x[1], 2) + pow(p1.x[2] - p2.x[2], 2) + pow(p1.y[0] - p2.y[0], 2) + pow(p1.y[1] - p2.y[1], 2) + pow(p1.y[2] - p2.y[2], 2));

    printf("\nDistance between points P1 and P2: %.2f", distance);

    return 0;
}

void print_point(Point *point) {
    printf("(%lf, ", point->x[0]);
    for (int i = 1; i < N; i++) {
        printf("%lf, ", point->x[i]);
    }
    printf("%lf, ", point->y[0]);
    for (int i = 1; i < M; i++) {
        printf("%lf)", point->y[i]);
    }
}