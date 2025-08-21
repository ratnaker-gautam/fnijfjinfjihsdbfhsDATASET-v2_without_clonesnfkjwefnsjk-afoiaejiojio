//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 30
#define ROMEO 11
#define JULIET 25

typedef struct {
    int x, y;
} cell;

bool is_alive(int grid[WIDTH][HEIGHT], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        return false;
    return grid[x][y];
}

int neighbors(int grid[WIDTH][HEIGHT], int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if ((i != x || j != y) && is_alive(grid, i, j))
                count++;
        }
    }
    count -= is_alive(grid, x, y);
    return count;
}

void print_grid(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf(is_alive(grid, i, j) ? "#" : ".");
        }
        printf("\n");
    }
}

void update(int grid[WIDTH][HEIGHT]) {
    int new_grid[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            new_grid[i][j] = is_alive(grid, i, j);

            int n = neighbors(grid, i, j);
            if (is_alive(grid, i, j) && (n < 2 || n > 3))
                new_grid[i][j] = false;
            else if (!is_alive(grid, i, j) && n == 3)
                new_grid[i][j] = true;
        }
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

void setup(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == ROMEO || j == JULIET)
                grid[i][j] = true;
            else
                grid[i][j] = false;
        }
    }
}

int main() {
    srand(time(NULL));

    int grid[WIDTH][HEIGHT];
    setup(grid);

    for (int i = 0; i < 10; i++) {
        print_grid(grid);
        printf("\n");
        update(grid);
        printf("\n");
        system("clear"); // or use system("cls") for Windows
    }

    return 0;
}