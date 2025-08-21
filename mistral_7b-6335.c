//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 51
#define HEIGHT 25

typedef struct {
    int x, y;
} Point;

bool is_alive(int grid[WIDTH][HEIGHT], int x, int y) {
    return grid[x][y] > 0;
}

int count_neighbors(int grid[WIDTH][HEIGHT], int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < WIDTH && j >= 0 && j < HEIGHT && !(i == x && j == y)) {
                count += is_alive(grid, i, j) ? 1 : 0;
            }
        }
    }
    return count;
}

void print_grid(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(is_alive(grid, j, i) ? "#" : ".");
        }
        printf("\n");
    }
}

void update_grid(int grid[WIDTH][HEIGHT]) {
    int new_grid[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = count_neighbors(grid, i, j);
            new_grid[i][j] = is_alive(grid, i, j) ? (neighbors < 2 || neighbors > 3 ? 0 : 1) : (neighbors == 3 ? 1 : 0);
        }
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));

    int grid[WIDTH][HEIGHT] = {0};

    int x, y;

    printf("Initial state:\n");
    print_grid(grid);

    for (int i = 0; i < 10; i++) {
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (is_alive(grid, x, y));

        grid[x][y] = 1;
    }

    printf("\nState after placing %d random cells:\n", 10);
    print_grid(grid);

    for (int step = 0; step < 50; step++) {
        update_grid(grid);
        printf("\nState after %d steps:\n", step + 1);
        print_grid(grid);
        sleep(100);
        system("clear");
    }

    return 0;
}