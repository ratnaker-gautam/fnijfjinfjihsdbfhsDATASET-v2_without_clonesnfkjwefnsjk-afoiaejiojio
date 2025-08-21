//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 64
#define BOUNDARY 1

typedef struct cell {
    int x, y;
    bool alive;
} cell;

void print_board(cell grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            cell c = grid[j][i];
            printf(c.alive ? "#" : ".");
        }
        printf("\n");
    }
}

void initialize_randomly(cell grid[WIDTH][HEIGHT], float density) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            cell* c = &grid[j][i];
            c->alive = rand() < RAND_MAX * density;
        }
    }
}

int count_neighbors(cell grid[WIDTH][HEIGHT], int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; ++i) {
        for (int j = y - 1; j <= y + 1; ++j) {
            if (i == x && j == y)
                continue;
            int nx = i < 0 ? WIDTH + i : (i >= WIDTH ? i - WIDTH : i);
            int ny = j < 0 ? HEIGHT + j : (j >= HEIGHT ? j - HEIGHT : j);
            count += grid[nx][ny].alive;
        }
    }
    return count;
}

void next_generation(cell grid[WIDTH][HEIGHT]) {
    cell new_grid[WIDTH][HEIGHT];
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int x = j, y = i;
            new_grid[x][y].alive = count_neighbors(grid, x, y) == 3 || (grid[x][y].alive && count_neighbors(grid, x, y) == 2);
        }
    }
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            cell* old = &grid[j][i];
            cell* new = &new_grid[j][i];
            old->alive = new->alive;
        }
    }
}

int main() {
    srand(time(NULL));

    cell grid[WIDTH][HEIGHT];
    initialize_randomly(grid, 0.4);

    int generation = 0;
    while (true) {
        print_board(grid);
        next_generation(grid);
        generation++;
        printf("Generation %d\n", generation);
    }

    return 0;
}