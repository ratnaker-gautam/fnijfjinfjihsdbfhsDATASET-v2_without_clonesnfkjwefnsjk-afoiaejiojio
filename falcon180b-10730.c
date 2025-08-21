//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 16
#define M 16
#define Q 101
#define P 1000000007

int A[N][M];
int B[M][N];
int C[N][N];
int D[M][M];
int E[N][M];
int F[M][N];

void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            A[i][j] = rand() % Q;
            B[j][i] = rand() % Q;
        }
    }
}

void multiply(int X[N][M], int Y[M][N], int Z[N][M]) {
    int i, j, k;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            C[i][j] = 0;
            for (k = 0; k < M; k++) {
                C[i][j] += X[i][k] * Y[k][j];
                C[i][j] %= P;
            }
        }
    }
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            Z[i][j] = C[i][j];
        }
    }
}

void print_matrix(int X[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", X[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int i, j;
    srand(time(0));
    init();
    printf("A:\n");
    print_matrix(A);
    printf("\nB:\n");
    print_matrix(B);
    multiply(A, B, C);
    printf("\nC:\n");
    print_matrix(C);
    return 0;
}