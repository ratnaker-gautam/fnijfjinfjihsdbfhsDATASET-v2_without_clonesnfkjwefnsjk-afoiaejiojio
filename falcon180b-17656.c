//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50

void init(int grid[HEIGHT][WIDTH]) {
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
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int grid[HEIGHT][WIDTH]) {
    int i, j, count;
    int new_grid[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            count = 0;

            if (i > 0 && grid[i-1][j]) count++;
            if (i < HEIGHT-1 && grid[i+1][j]) count++;
            if (j > 0 && grid[i][j-1]) count++;
            if (j < WIDTH-1 && grid[i][j+1]) count++;

            if (grid[i][j] && count == 2 || count == 3) {
                new_grid[i][j] = 1;
            } else if (grid[i][j] && count < 2 || count > 3) {
                new_grid[i][j] = 0;
            } else if (count == 3) {
                new_grid[i][j] = 1;
            } else {
                new_grid[i][j] = 0;
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH];
    srand(time(NULL));
    init(grid);

    while (1) {
        print_grid(grid);
        next_generation(grid);
        usleep(100000);
    }

    return 0;
}