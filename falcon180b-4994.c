//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define NUM_DROPS 1000

int grid[HEIGHT][WIDTH];
int num_filled;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
    num_filled = 0;
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k, count = 0;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                count = 0;
                if (i > 0 && grid[i-1][j] == 1) {
                    count++;
                }
                if (i < HEIGHT-1 && grid[i+1][j] == 1) {
                    count++;
                }
                if (j > 0 && grid[i][j-1] == 1) {
                    count++;
                }
                if (j < WIDTH-1 && grid[i][j+1] == 1) {
                    count++;
                }
                if (count!= 1) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    int x, y;
    for (int i = 0; i < NUM_DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            num_filled++;
        }
    }
    printf("Initial grid:\n");
    print_grid();
    percolate();
    printf("\nGrid after percolation:\n");
    print_grid();
    printf("Number of sites filled: %d\n", num_filled);
    return 0;
}