//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 100
#define COLS 100
#define MAX_ITERATIONS 10000

int grid[ROWS][COLS];
int visited[ROWS][COLS];

void initialize_grid(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
            visited[i][j] = 0;
        }
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return;
    }
    if (grid[x][y] == 0 && visited[x][y] == 0) {
        visited[x][y] = 1;
        int neighbors = 0;
        for (int i = -1; i < 2; i++) {
            for (int j = -1; j < 2; j++) {
                int new_x = x + i;
                int new_y = y + j;
                if (new_x >= 0 && new_x < ROWS && new_y >= 0 && new_y < COLS) {
                    neighbors++;
                }
            }
        }
        if (neighbors >= 4) {
            percolate(x + 1, y);
            percolate(x - 1, y);
            percolate(x, y + 1);
            percolate(x, y - 1);
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    int i = 0;
    int num_percolated = 0;
    while (i < MAX_ITERATIONS) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == 0 && visited[x][y] == 0) {
            num_percolated++;
            visited[x][y] = 1;
            percolate(x, y);
        }
        i++;
    }
    printf("Number of percolated cells: %d\n", num_percolated);
    return 0;
}