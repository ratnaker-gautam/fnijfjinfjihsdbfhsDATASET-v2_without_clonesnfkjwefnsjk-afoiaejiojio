//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    int A[WIDTH][HEIGHT];
    int B[WIDTH][HEIGHT];
    int C[WIDTH][HEIGHT];
    int D[WIDTH][HEIGHT];

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            A[i][j] = 0;
            B[i][j] = 0;
            C[i][j] = 0;
            D[i][j] = 0;
        }
    }

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == 0 && j == 0) {
                A[i][j] = 1;
            } else if (i == 0) {
                A[i][j] = A[i][j - 1];
            } else if (j == 0) {
                A[i][j] = A[i - 1][j];
            } else {
                A[i][j] = A[i - 1][j] + A[i][j - 1];
            }
        }
    }

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == 0 && j == 0) {
                B[i][j] = 1;
            } else if (i == 0) {
                B[i][j] = B[i][j - 1];
            } else if (j == 0) {
                B[i][j] = B[i - 1][j];
            } else {
                B[i][j] = B[i - 1][j] + B[i][j - 1];
            }
        }
    }

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == 0 && j == 0) {
                C[i][j] = 1;
            } else if (i == 0) {
                C[i][j] = C[i][j - 1];
            } else if (j == 0) {
                C[i][j] = C[i - 1][j];
            } else {
                C[i][j] = C[i - 1][j] + C[i][j - 1];
            }
        }
    }

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == 0 && j == 0) {
                D[i][j] = 1;
            } else if (i == 0) {
                D[i][j] = D[i][j - 1];
            } else if (j == 0) {
                D[i][j] = D[i - 1][j];
            } else {
                D[i][j] = D[i - 1][j] + D[i][j - 1];
            }
        }
    }

    while (1) {
        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                if (A[i][j] > 0) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("\n");

        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                if (B[i][j] > 0) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("\n");

        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                if (C[i][j] > 0) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("\n");

        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                if (D[i][j] > 0) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("\n");

        usleep(50000);
    }

    return 0;
}