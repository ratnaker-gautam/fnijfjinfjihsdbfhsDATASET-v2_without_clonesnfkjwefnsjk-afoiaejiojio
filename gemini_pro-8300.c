//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N             20
#define P             0.5
#define PC            0.6

typedef struct {
    int open;
    int full;
} site;

site grid[N][N];

void init(void) {
    int i, j;

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++) {
            grid[i][j].open = 0;
            grid[i][j].full = 0;
        }
}

void open(int i, int j) {
    if (i >= 0 && i < N && j >= 0 && j < N && !grid[i][j].open) {
        grid[i][j].open = 1;
        if (drand48() < PC)
            grid[i][j].full = 1;
    }
}

int main(void) {
    int i, j, k, count;
    double p;

    for (p = P; p <= 1.0; p += 0.1) {
        count = 0;
        for (k = 0; k < 1000; k++) {
            init();
            for (i = 0; i < N; i++)
                for (j = 0; j < N; j++)
                    if (drand48() < p)
                        open(i, j);
            for (i = 0; i < N; i++)
                if (grid[i][0].full)
                    count++;
        }
        printf("%lf %lf\n", p, (double)count / 1000);
    }

    return 0;
}