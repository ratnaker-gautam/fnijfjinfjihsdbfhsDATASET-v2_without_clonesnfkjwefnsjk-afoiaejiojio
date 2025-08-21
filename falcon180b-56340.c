//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

int a[N][M];

void init() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            a[i][j] = rand() % 100;
        }
    }
}

void print_matrix() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }
}

void add_matrices() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            a[i][j] += rand() % 100;
        }
    }
}

void multiply_matrices() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            for (int k = 0; k < N; k++) {
                a[i][j] += a[i][k] * a[k][j];
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    print_matrix();
    add_matrices();
    print_matrix();
    multiply_matrices();
    print_matrix();
    return 0;
}