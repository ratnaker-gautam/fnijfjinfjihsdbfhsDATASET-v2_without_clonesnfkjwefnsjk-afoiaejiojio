//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define GRID_SIZE (WIDTH * HEIGHT)
#define ALIVE 1
#define DEAD 0

int grid[GRID_SIZE];
int next_grid[GRID_SIZE];

int count_neighbors(int x, int y) {
    int neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            if ((i!= 0 || j!= 0) && grid[(y * WIDTH) + x]!= DEAD) {
                neighbors += grid[(ny * WIDTH) + nx];
            }
        }
    }
    return neighbors;
}

void update() {
    for (int i = 0; i < GRID_SIZE; i++) {
        next_grid[i] = 0;
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i] == ALIVE) {
            int neighbors = count_neighbors(i % WIDTH, i / WIDTH);
            if (neighbors == 2 || neighbors == 3) {
                next_grid[i] = ALIVE;
            } else if (neighbors > 3) {
                next_grid[i] = DEAD;
            }
        } else if (grid[i] == DEAD) {
            int neighbors = count_neighbors(i % WIDTH, i / WIDTH);
            if (neighbors == 3) {
                next_grid[i] = ALIVE;
            }
        }
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i] = next_grid[i];
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[(i * WIDTH) + j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i] = rand() % 2;
    }
    printf("Initial grid:\n");
    print_grid();
    for (int i = 0; i < 10; i++) {
        update();
        printf("\n");
        print_grid();
        printf("\n");
    }
    return 0;
}