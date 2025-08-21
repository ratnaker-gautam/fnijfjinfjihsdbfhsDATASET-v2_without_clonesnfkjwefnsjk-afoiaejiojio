//LLAMA2-13B DATASET v1.0 Category: Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 10
#define M 5
#define K 3

int main() {
    int i, j, k, n, m;
    char str[N][M];
    float num[N][M][K];
    int random_num[N][M][K];

    // Initialize random numbers
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            for (k = 0; k < K; k++) {
                random_num[i][j][k] = (i * M * K) + (j * K) + k;
            }
        }
    }

    // Print the random numbers
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            for (k = 0; k < K; k++) {
                printf("%.3f ", random_num[i][j][k]);
            }
            printf("\n");
        }
    }

    // Calculate the sum of the products of the random numbers
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            for (k = 0; k < K; k++) {
                float sum = 0;
                for (int l = 0; l < K; l++) {
                    sum += random_num[i][j][l] * random_num[i][j][k];
                }
                num[i][j][k] = sum;
            }
        }
    }

    // Print the sum of the products
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            for (k = 0; k < K; k++) {
                printf("%.3f ", num[i][j][k]);
            }
            printf("\n");
        }
    }

    return 0;
}