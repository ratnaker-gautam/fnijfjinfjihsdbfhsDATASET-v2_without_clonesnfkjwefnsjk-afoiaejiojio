//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, j;
    int n = 40;
    int p = 0.5;
    int m = 0;
    srand(time(NULL));

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            int r = rand() % 2;
            if (r == 0) {
                m++;
            } else {
                m--;
            }
        }
    }

    printf("The initial configuration is:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%3d", m);
        }
        printf("\n");
    }

    printf("\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            int neighbors = 0;
            int r = rand() % 2;
            if (r == 0) {
                m++;
            } else {
                m--;
            }
            if (i > 0 && j > 0) {
                neighbors += m;
            }
            if (i > 0) {
                neighbors += m;
            }
            if (j > 0) {
                neighbors += m;
            }
            if (i < n - 1) {
                neighbors += m;
            }
            if (j < n - 1) {
                neighbors += m;
            }
            if (i > 0 && j < n - 1) {
                neighbors += m;
            }
            if (i < n - 1 && j > 0) {
                neighbors += m;
            }
            if (i > 0 && j > 0 && m == 3) {
                neighbors += 1;
            }
            if (i > 0 && j > 0 && m == 2) {
                neighbors += 1;
            }
            if (i > 0 && j < n - 1 && m == 2) {
                neighbors += 1;
            }
            if (i < n - 1 && j > 0 && m == 2) {
                neighbors += 1;
            }
            if (i < n - 1 && j < n - 1 && m == 2) {
                neighbors += 1;
            }
            if (i > 0 && j < n - 1 && m == 3) {
                neighbors += 1;
            }
            if (i < n - 1 && j > 0 && m == 3) {
                neighbors += 1;
            }
            if (i < n - 1 && j < n - 1 && m == 3) {
                neighbors += 1;
            }

            if (neighbors == 3) {
                m++;
            } else if (neighbors == 2) {
                m++;
            } else {
                m--;
            }
        }
    }

    printf("The next configuration is:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%3d", m);
        }
        printf("\n");
    }

    return 0;
}