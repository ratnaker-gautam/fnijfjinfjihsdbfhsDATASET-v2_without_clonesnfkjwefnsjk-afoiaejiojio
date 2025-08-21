//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 1000
#define WIDTH 2000
#define CELL_SIZE 2

void init_grid(int grid[HEIGHT][WIDTH]);
void print_grid(int grid[HEIGHT][WIDTH]);
void next_generation(int grid[HEIGHT][WIDTH]);

int main() {
    int grid[HEIGHT][WIDTH];
    int i, j;

    init_grid(grid);

    while (1) {
        system("clear");
        print_grid(grid);
        next_generation(grid);
        usleep(100000);
    }

    return 0;
}

void init_grid(int grid[HEIGHT][WIDTH]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

void next_generation(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];
    int i, j, k;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int count = 0;

            for (k = -1; k <= 1; k++) {
                int x = i + k;
                int y = j + k;

                if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
                    count += grid[x][y];
                }
            }

            if (grid[i][j] == 1 && (count < 2 || count > 3)) {
                new_grid[i][j] = 0;
            } else if (grid[i][j] == 0 && count == 3) {
                new_grid[i][j] = 1;
            } else {
                new_grid[i][j] = grid[i][j];
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}