//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define P_THRESH 0.5

int grid[SIZE][SIZE];
int size = SIZE;

void init_grid() {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_adjacent(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    if (x < size - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (y < size - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void generate_grid() {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if ((double)rand() / RAND_MAX < P_THRESH) {
                grid[i][j] = 1;
            }
        }
    }
}

int cluster_analysis(int x, int y) {
    int count = 0;
    if (grid[x][y] == 0) {
        return 0;
    }
    grid[x][y] = 0;
    count++;
    count += cluster_analysis(x + 1, y);
    count += cluster_analysis(x - 1, y);
    count += cluster_analysis(x, y + 1);
    count += cluster_analysis(x, y - 1);
    return count;
}

int percolate() {
    for (int i = 0; i < size; i++) {
        if (grid[i][0] == 1) {
            int count = cluster_analysis(i, 0);
            if (count > (size * size / 2)) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    init_grid();
    generate_grid();
    print_grid();
    int result = percolate();
    printf("Percolation: %s\n", result ? "yes" : "no");
    return 0;
}