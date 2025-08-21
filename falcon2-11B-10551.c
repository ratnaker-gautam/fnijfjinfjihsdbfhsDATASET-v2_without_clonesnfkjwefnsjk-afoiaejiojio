//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct node {
    int x;
    int y;
    int z;
    int occupied;
} node;

int main() {
    int n = 10; // number of nodes in the grid
    node nodes[n * n]; // create a 2D array of nodes
    int i, j;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            nodes[i * n + j].x = i;
            nodes[i * n + j].y = j;
            nodes[i * n + j].z = 0;
            nodes[i * n + j].occupied = 0;
        }
    }

    // simulate percolation process
    int num_neighbors;
    int t = 0;
    int count = 0;
    int occupied_neighbors;

    srand(time(NULL));

    while (t < 1000) {
        count = 0;
        occupied_neighbors = 0;

        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (nodes[i * n + j].occupied == 1) {
                    num_neighbors = 0;
                    for (int k = -1; k <= 1; k += 2) {
                        for (int l = -1; l <= 1; l += 2) {
                            if ((k == 0 && l == 0) || (k == -1 && l == 0) || (k == 0 && l == -1) || (k == 1 && l == 0) || (k == 0 && l == 1) || (k == -1 && l == 1) || (k == 1 && l == 1)) {
                                if (i + k < 0 || j + l < 0 || i + k >= n || j + l >= n) {
                                    continue;
                                }
                                if (nodes[(i + k) * n + (j + l)].occupied == 1) {
                                    num_neighbors++;
                                }
                            }
                        }
                    }

                    if (num_neighbors >= 4) {
                        nodes[i * n + j].occupied = 1;
                        count++;
                    }
                }
            }
        }

        t++;
        printf("t = %d, num of occupied nodes = %d\n", t, count);
    }

    return 0;
}