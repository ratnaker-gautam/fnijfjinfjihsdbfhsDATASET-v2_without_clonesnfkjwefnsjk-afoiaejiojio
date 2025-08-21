//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void percolation_simulator(int n, int p) {
    int i, j, k, m, l, s, t, u;
    int visited[n];
    int connected_components = 0;

    for (i = 0; i < n; i++) {
        visited[i] = 0;
    }

    for (i = 0; i < n; i++) {
        if (rand() % 100 < p) {
            visited[i] = 1;
        }
    }

    for (i = 0; i < n; i++) {
        if (visited[i] == 1) {
            s = i;
            visited[i] = 0;
            connected_components++;
            for (j = 0; j < n; j++) {
                if (visited[j] == 1 && j!= s) {
                    visited[j] = 0;
                    for (k = 0; k < n; k++) {
                        if (visited[k] == 1 && k!= j && k!= s) {
                            visited[k] = 0;
                        }
                    }
                }
            }
        }
    }

    printf("Connected components: %d\n", connected_components);
}

int main() {
    int n = 20;
    int p = 0.3;

    srand(time(NULL));

    percolation_simulator(n, p);

    return 0;
}