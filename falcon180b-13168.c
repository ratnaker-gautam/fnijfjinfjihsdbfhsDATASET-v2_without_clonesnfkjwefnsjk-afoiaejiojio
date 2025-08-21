//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Number of sites
#define M 3 // Number of neighbors
#define P 0.5 // Probability of site being open
#define T 100 // Number of time steps

int sites[N][M]; // Array to store site connectivity

void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            sites[i][j] = -1; // Initialize all neighbors as -1 (invalid)
        }
    }
}

int is_open(int i, int j) {
    return sites[i][j] >= 0;
}

int count_open_neighbors(int i, int j) {
    int count = 0;
    int dx[] = {0, 1, 0, -1};
    int dy[] = {-1, 0, 1, 0};
    int k;
    for (k = 0; k < M; k++) {
        int x = i + dx[k];
        int y = j + dy[k];
        if (x >= 0 && x < N && y >= 0 && y < N && is_open(x, y)) {
            count++;
        }
    }
    return count;
}

int percolate() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (is_open(i, j) && count_open_neighbors(i, j) == 0) {
                sites[i][j] = -1; // Close the site
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    init();
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (rand() % 100 < P) {
                sites[i][j] = 0; // Open the site
            }
        }
    }
    for (i = 0; i < T; i++) {
        percolate();
        printf("Iteration %d:\n", i);
        for (j = 0; j < N; j++) {
            for (int k = 0; k < M; k++) {
                printf("%d ", sites[j][k]);
            }
            printf("\n");
        }
        printf("\n");
    }
    return 0;
}