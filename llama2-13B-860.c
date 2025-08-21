//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Gaussian Elimination Algorithm
void gea(double a[10][10], int n) {
    int i, j, k;
    double temp;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == j) {
                a[i][j] = 1;
            } else {
                a[i][j] = 0;
            }
        }
    }

    for (k = 0; k < n - 1; k++) {
        for (i = k + 1; i < n; i++) {
            for (j = k + 1; j < n; j++) {
                if (a[i][k] != 0) {
                    temp = a[i][k];
                    for (int l = k + 1; l < n; l++) {
                        a[i][l] -= a[k][l] * temp;
                    }
                }
            }
        }
    }
}

int main() {
    double a[10][10] = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
                          {2, 4, 6, 8, 10, 12, 14, 16, 18, 20},
                          {3, 6, 9, 12, 15, 18, 21, 24, 27, 30},
                          {4, 8, 12, 16, 20, 24, 28, 32, 36, 40},
                          {5, 10, 15, 20, 25, 30, 35, 40, 45, 50},
                          {6, 12, 18, 24, 30, 36, 42, 48, 54, 60},
                          {7, 14, 21, 28, 35, 42, 49, 56, 63, 70},
                          {8, 16, 24, 32, 40, 48, 56, 64, 72, 80},
                          {9, 18, 27, 36, 45, 54, 63, 72, 81, 90},
                          {10, 20, 30, 40, 50, 60, 70, 80, 90, 100}};
    int n = 10;

    gea(a, n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%.2f ", a[i][j]);
        }
        printf("\n");
    }

    return 0;
}