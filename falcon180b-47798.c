//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define POPULATION_DENSITY 0.5

enum cell_state {
    ALIVE,
    DEAD
};

struct cell {
    enum cell_state state;
    int age;
};

void init_population(struct cell grid[HEIGHT][WIDTH]) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j].state = (rand() % 2 == 0)? ALIVE : DEAD;
            grid[i][j].age = 0;
        }
    }
}

void print_grid(const struct cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j].state == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(const struct cell grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            int nx = (x + i + HEIGHT) % HEIGHT;
            int ny = (y + j + WIDTH) % WIDTH;

            if ((i!= 0 || j!= 0) && grid[nx][ny].state == ALIVE) {
                ++count;
            }
        }
    }

    return count;
}

void next_generation(struct cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int neighbors = count_neighbors(grid, i, j);

            if (grid[i][j].state == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    grid[i][j].state = DEAD;
                } else {
                    grid[i][j].age = (grid[i][j].age + 1) % 6;
                }
            } else {
                if (neighbors == 3) {
                    grid[i][j].state = ALIVE;
                    grid[i][j].age = 0;
                }
            }
        }
    }
}

int main() {
    struct cell grid[HEIGHT][WIDTH];

    init_population(grid);

    while (1) {
        print_grid(grid);
        next_generation(grid);
        usleep(100000);
    }

    return 0;
}