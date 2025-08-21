//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30

int grid[HEIGHT][WIDTH];
int num_filled;
int num_empty;
int num_visited;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y;
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 0 && (x > 0 && grid[x-1][y] == 1) || (x < HEIGHT-1 && grid[x+1][y] == 1) || (y > 0 && grid[x][y-1] == 1) || (y < WIDTH-1 && grid[x][y+1] == 1)) {
            grid[x][y] = 1;
            num_filled++;
        } else {
            grid[x][y] = 0;
            num_empty++;
        }
    }
}

int main() {
    init_grid();
    percolate();
    print_grid();
    printf("Number of filled cells: %d\n", num_filled);
    printf("Number of empty cells: %d\n", num_empty);
    return 0;
}