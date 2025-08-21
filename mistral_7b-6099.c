//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 21
#define CELL_SIZE 3

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    bool alive;
    int neighbors;
} Cell;

void print_board(Cell grid[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(
                "%s",
                (grid[x][y].alive ? "#" : ".")
            );
        }
        printf("\n");
    }
}

void update_cell(Cell *cell, int x, int y, Cell grid[WIDTH][HEIGHT]) {
    cell->neighbors = 0;

    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if ((i == x && j == y) || (i < 0 || i >= WIDTH || j < 0 || j >= HEIGHT))
                continue;

            Cell neighbor = grid[i][j];
            cell->neighbors += neighbor.alive ? 1 : 0;
        }
    }

    cell->alive = false;

    if (cell->neighbors < 2 || cell->neighbors > 3)
        return;

    if (cell->neighbors == 3 || (cell->alive && cell->neighbors == 2))
        cell->alive = true;
}

int main() {
    srand(time(NULL));

    Cell grid[WIDTH][HEIGHT];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[x][y].alive = rand() % 2;
        }
    }

    printf("Initial state:\n");
    print_board(grid);

    for (int iter = 0; iter < 5; iter++) {
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                update_cell(&grid[x][y], x, y, grid);
            }
        }

        printf("\nIteration %d:\n", iter + 1);
        print_board(grid);
        printf("\n");
    }

    return 0;
}