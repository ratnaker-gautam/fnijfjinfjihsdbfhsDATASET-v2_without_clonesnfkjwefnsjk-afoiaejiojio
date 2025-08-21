//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 80
#define NUM_CELLS (ROWS * COLS)

typedef struct {
    int x;
    int y;
    int age;
    int live_neighbours;
} Cell;

Cell grid[NUM_CELLS];

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CELLS; i++) {
        grid[i].x = rand() % ROWS;
        grid[i].y = rand() % COLS;
        grid[i].age = 0;
        grid[i].live_neighbours = 0;
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[(i * COLS) + j].live_neighbours == 3) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void count_live_neighbours(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                if (grid[nx * COLS + ny].live_neighbours == 3) {
                    count++;
                }
            }
        }
    }
    grid[y * COLS + x].live_neighbours = count;
}

void next_generation() {
    for (int i = 0; i < NUM_CELLS; i++) {
        grid[i].age++;
    }
    for (int i = 0; i < NUM_CELLS; i++) {
        int x = grid[i].x;
        int y = grid[i].y;
        count_live_neighbours(x, y);
        if (grid[i].live_neighbours == 2 || grid[i].live_neighbours == 3) {
            grid[i].age = 0;
        } else {
            grid[i].age = -1;
        }
    }
}

int main() {
    init_grid();
    int generation = 0;
    while (1) {
        system("clear");
        print_grid();
        printf("Generation: %d\n", generation);
        next_generation();
        generation++;
        usleep(100000);
    }
    return 0;
}