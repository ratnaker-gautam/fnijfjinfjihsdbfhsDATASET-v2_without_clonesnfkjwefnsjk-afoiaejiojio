//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define DELAY 75000

int main() {
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    int a[WIDTH][HEIGHT];

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            a[i][j] = 0;
        }
    }

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == 0 || j == 0) {
                a[i][j] = 1;
            } else {
                a[i][j] = a[i - 1][j] + a[i][j - 1];
            }
        }
    }

    while (1) {
        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                if (a[i][j] == 1) {
                    printf(" ");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }

        usleep(DELAY);

        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                a[i][j] = (a[i][j] + 1) % 2;
            }
        }
    }

    return 0;
}