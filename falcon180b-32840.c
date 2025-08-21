//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define POPULATION_DENSITY 0.5

enum {
    ALIVE = 1,
    DEAD = 0
};

typedef struct {
    int x;
    int y;
    int state;
} Cell;

void init_population(Cell grid[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].state = rand() % 2? ALIVE : DEAD;
        }
    }
}

void print_population(const Cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j].state == ALIVE? '*' : '.');
        }
        printf("\n");
    }
}

void next_generation(Cell grid[HEIGHT][WIDTH]) {
    Cell new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = 0;

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k!= 0 || l!= 0) && (i + k >= 0 && i + k < HEIGHT) && (j + l >= 0 && j + l < WIDTH)) {
                        alive_neighbors += grid[i + k][j + l].state == ALIVE? 1 : 0;
                    }
                }
            }

            if (grid[i][j].state == ALIVE) {
                new_grid[i][j].state = alive_neighbors < 2 || alive_neighbors > 3? DEAD : ALIVE;
            } else {
                new_grid[i][j].state = alive_neighbors == 3? ALIVE : DEAD;
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    Cell grid[HEIGHT][WIDTH];
    init_population(grid);

    while (1) {
        print_population(grid);
        next_generation(grid);
        usleep(100000);
    }

    return 0;
}