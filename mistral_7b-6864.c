//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 41
#define GRID_SIZE (WIDTH * HEIGHT)
#define CELL_SIZE 3

typedef struct {
    int x, y;
} point;

typedef struct {
    int alive;
    point neighbor_count;
} cell;

void print_grid(cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf(grid[j][i].alive ? "O" : ".");
        }
        printf("\n");
    }
}

void count_neighbors(point p, cell grid[WIDTH][HEIGHT], int count[2]) {
    int i, j;

    for (i = p.y - 1; i <= p.y + 1; i++) {
        for (j = p.x - 1; j <= p.x + 1; j++) {
            if (i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH)
                continue;
            if (i == p.y && j == p.x)
                continue;
            count[0] += grid[j][i].alive;
        }
    }
}

void update(point p, cell grid[WIDTH][HEIGHT]) {
    int neighbor_count[2] = {0};

    count_neighbors(p, grid, neighbor_count);

    if (grid[p.x][p.y].alive) {
        if (neighbor_count[0] < 2 || neighbor_count[0] > 3)
            grid[p.x][p.y].alive = 0;
    } else {
        if (neighbor_count[0] == 3)
            grid[p.x][p.y].alive = 1;
    }
}

void iterate(cell grid[WIDTH][HEIGHT]) {
    int i, j;
    point p;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            p.x = j;
            p.y = i;
            update(p, grid);
        }
    }
}

int main(void) {
    srand(time(NULL));

    cell grid[WIDTH][HEIGHT];
    int i, j;

    memset(grid, 0, GRID_SIZE * sizeof(cell));

    // Set initial cells randomly
    for (i = 0; i < GRID_SIZE / 2; i++) {
        do {
            j = rand() % GRID_SIZE;
        } while (grid[j / WIDTH][j % WIDTH].alive);

        grid[j / WIDTH][j % WIDTH].alive = 1;
    }

    for (i = 0; i < 5; i++) {
        print_grid(grid);
        iterate(grid);
        sleep(CELL_SIZE);
    }

    return 0;
}