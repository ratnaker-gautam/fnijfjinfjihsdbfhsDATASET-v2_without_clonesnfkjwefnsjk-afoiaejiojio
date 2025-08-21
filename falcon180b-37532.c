//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ROW 10
#define COL 10
#define MAX_ITER 1000

typedef struct {
    int x, y;
} Cell;

int percolation(int grid[ROW][COL], int num_cells, Cell cells[num_cells]) {
    for (int i = 0; i < num_cells; i++) {
        int x = rand() % ROW;
        int y = rand() % COL;
        while (grid[x][y]!= 0) {
            x = rand() % ROW;
            y = rand() % COL;
        }
        cells[i].x = x;
        cells[i].y = y;
        grid[x][y] = 1;
    }
    return 0;
}

int check_neighbors(int grid[ROW][COL], int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) count++;
    if (x < ROW-1 && grid[x+1][y] == 1) count++;
    if (y > 0 && grid[x][y-1] == 1) count++;
    if (y < COL-1 && grid[x][y+1] == 1) count++;
    if (count > 1) return 1;
    else return 0;
}

int iterate(int grid[ROW][COL], int num_cells, Cell cells[num_cells]) {
    int count = 0;
    for (int i = 0; i < num_cells; i++) {
        int x = cells[i].x;
        int y = cells[i].y;
        if (check_neighbors(grid, x, y)) {
            grid[x][y] = 0;
            count++;
        }
    }
    if (count == 0) return 1;
    else return 0;
}

int main() {
    srand(time(NULL));
    int grid[ROW][COL] = {0};
    int num_cells = 50;
    Cell cells[num_cells];
    percolation(grid, num_cells, cells);

    for (int i = 0; i < MAX_ITER; i++) {
        iterate(grid, num_cells, cells);
        printf("Iteration %d\n", i);
        for (int j = 0; j < ROW; j++) {
            for (int k = 0; k < COL; k++) {
                if (grid[j][k] == 1) {
                    printf(".");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        fflush(stdout);
    }

    return 0;
}