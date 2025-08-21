//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 51
#define HEIGHT 51
#define CHAOS_THRESHOLD 25

typedef struct {
    int x, y;
} Cell;

Cell grid[WIDTH][HEIGHT];

void print_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf(grid[j][i].x ? "#" : ".");
        }
        printf("\n");
    }
}

int live_neighbors_count(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;
            int new_x = x + j, new_y = y + i;
            if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
                count += grid[new_x][new_y].x;
            }
        }
    }
    return count;
}

void next_generation() {
    Cell temp[WIDTH][HEIGHT];

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            temp[j][i].x = live_neighbors_count(j, i) == 3 ||
                          (grid[j][i].x && live_neighbors_count(j, i) == 2);
        }
    }

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[j][i] = temp[j][i];
        }
    }
}

void randomize_grid() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[j][i].x = rand() % 2;
        }
    }

    int chaos_count = 0;
    while (chaos_count < CHAOS_THRESHOLD) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (grid[x][y].x);
        grid[x][y].x = 0;
        ++chaos_count;
    }
}

int main() {
    randomize_grid();

    for (int i = 0; i < 5; ++i) {
        print_grid();
        next_generation();
        printf("\n");
    }

    return 0;
}