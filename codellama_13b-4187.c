//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x;
    int y;
    int state;
} Cell;

Cell grid[WIDTH][HEIGHT];

void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].state = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].state) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue;
                    }
                    int neighbor_x = (grid[i][j].x + k + WIDTH) % WIDTH;
                    int neighbor_y = (grid[i][j].y + l + HEIGHT) % HEIGHT;
                    alive_neighbors += grid[neighbor_x][neighbor_y].state;
                }
            }
            if (alive_neighbors < 2 || alive_neighbors > 3) {
                grid[i][j].state = 0;
            } else if (alive_neighbors == 3) {
                grid[i][j].state = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < 100; i++) {
        update_grid();
        print_grid();
    }
    return 0;
}