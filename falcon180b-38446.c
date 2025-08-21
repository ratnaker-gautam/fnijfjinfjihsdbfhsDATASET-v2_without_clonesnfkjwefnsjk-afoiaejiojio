//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define NEIGHBORS 8

int grid[HEIGHT][WIDTH];

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(y + i + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH]) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (neighbors == 2 || neighbors == 3) {
                grid[i][j] = 1;
            } else if (neighbors > 3) {
                grid[i][j] = 0;
            } else {
                grid[i][j] = 1;
            }
        }
    }
}

int main() {
    init_grid();
    printf("Generation 0:\n");
    print_grid();

    for (int i = 0; i < 10; i++) {
        next_generation();
        printf("Generation %d:\n", i + 1);
        print_grid();
        fflush(stdout);
        usleep(500000);
    }

    return 0;
}