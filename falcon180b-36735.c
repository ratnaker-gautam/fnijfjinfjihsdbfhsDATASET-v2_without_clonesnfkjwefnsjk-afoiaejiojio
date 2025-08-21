//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10
#define THRESHOLD 0.5

int grid[ROW][COL];

void init_grid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) count++;
    if (x < ROW - 1 && grid[x + 1][y] == 1) count++;
    if (y > 0 && grid[x][y - 1] == 1) count++;
    if (y < COL - 1 && grid[x][y + 1] == 1) count++;
    return count;
}

int percolate() {
    int x, y;
    srand(time(NULL));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (grid[i][j] == 0) {
                x = i;
                y = j;
                if (count_neighbors(x, y) == 1) {
                    grid[x][y] = 1;
                }
            }
        }
    }
    return 0;
}

int main() {
    init_grid();
    percolate();
    print_grid();
    return 0;
}