//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

int main() {
    int width, height, i, j, k;
    int x[MAX_HEIGHT], y[MAX_HEIGHT], z[MAX_HEIGHT], c[MAX_HEIGHT][MAX_WIDTH];

    srand(time(NULL));

    for (i = 0; i < MAX_HEIGHT; i++) {
        x[i] = (rand() % (MAX_WIDTH - 1)) + 1;
        y[i] = (rand() % (MAX_WIDTH - 1)) + 1;
    }

    for (j = 0; j < MAX_HEIGHT; j++) {
        for (i = 0; i < MAX_WIDTH; i++) {
            c[j][i] = 0;
        }
    }

    for (i = 0; i < MAX_HEIGHT; i++) {
        z[i] = 0;
        for (j = 0; j < MAX_WIDTH; j++) {
            k = 0;
            while (k < MAX_ITERATIONS && fabs(z[i] * z[i] + c[i][j]) < 2.0) {
                z[i] = z[i] * z[i] + c[i][j];
                k++;
            }
            c[i][j] = k;
        }
    }

    for (i = 0; i < MAX_HEIGHT; i++) {
        for (j = 0; j < MAX_WIDTH; j++) {
            if (c[i][j] < MAX_ITERATIONS) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }

    return 0;
}