//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

typedef enum {
    DEAD,
    ALIVE
} cell_state;

cell_state grid[HEIGHT][WIDTH];

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(grid[i][j] == ALIVE ? "■" : " ");
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx < 0 || nx >= HEIGHT || ny < 0 || ny >= WIDTH) {
                continue;
            }
            count += grid[nx][ny] == ALIVE;
        }
    }
    return count;
}

void update_grid() {
    cell_state new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == ALIVE) {
                new_grid[i][j] = neighbors == 2 || neighbors == 3 ? ALIVE : DEAD;
            } else {
                new_grid[i][j] = neighbors == 3 ? ALIVE : DEAD;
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
    init_grid();

    // Set up initial pattern
    grid[10][10] = ALIVE;
    grid[10][11] = ALIVE;
    grid[10][12] = ALIVE;
    grid[11][10] = ALIVE;
    grid[11][11] = ALIVE;
    grid[12][10] = ALIVE;
    grid[12][11] = ALIVE;
    grid[12][12] = ALIVE;

    print_grid();

    // Run the simulation
    for (int i = 0; i < 100; i++) {
        update_grid();
        print_grid();
        printf("\n");
    }

    return 0;
}