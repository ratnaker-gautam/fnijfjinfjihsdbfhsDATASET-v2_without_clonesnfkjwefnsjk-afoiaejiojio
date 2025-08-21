//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void multiply(int m[3][3], int n[3][3]) {
    int i, j, k;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                m[i][j] += m[i][k] * n[k][j];
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int m[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int n[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};

    printf("Matrix 1:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%3d", m[i][j]);
            if (j < 2) {
                printf(" ");
            } else {
                printf("\n");
            }
        }
    }

    printf("\n");

    printf("Matrix 2:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%3d", n[i][j]);
            if (j < 2) {
                printf(" ");
            } else {
                printf("\n");
            }
        }
    }

    printf("\n");

    multiply(m, n);

    printf("Multiplied Matrix:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%3d", m[i][j]);
            if (j < 2) {
                printf(" ");
            } else {
                printf("\n");
            }
        }
    }

    return 0;
}