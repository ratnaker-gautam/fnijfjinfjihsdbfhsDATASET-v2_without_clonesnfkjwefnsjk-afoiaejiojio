//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define NUM_CARS 100

enum {
    EMPTY = '0',
    CAR = 'C',
    RED_LIGHT = 'R',
    GREEN_LIGHT = 'G'
};

void init_traffic_lights(char grid[][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = RED_LIGHT;
        }
    }
}

void place_cars(char grid[][COLS], int num_cars) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < num_cars; i++) {
        do {
            j = rand() % COLS;
        } while (grid[0][j]!= EMPTY);
        grid[0][j] = CAR;
    }
}

void print_grid(char grid[][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char grid[ROWS][COLS];
    init_traffic_lights(grid);
    place_cars(grid, NUM_CARS);

    int row = 0, col = 0;
    while (row < ROWS) {
        while (col < COLS) {
            if (grid[row][col] == CAR) {
                if (grid[row][col + 1] == EMPTY) {
                    grid[row][col] = EMPTY;
                    grid[row][col + 1] = CAR;
                    col++;
                } else if (grid[row][col - 1] == EMPTY) {
                    grid[row][col] = EMPTY;
                    grid[row][col - 1] = CAR;
                    col--;
                }
            } else if (grid[row][col] == RED_LIGHT) {
                grid[row][col] = GREEN_LIGHT;
            } else if (grid[row][col] == GREEN_LIGHT) {
                grid[row][col] = RED_LIGHT;
            }
            col++;
        }
        row++;
        col = 0;
    }

    print_grid(grid);

    return 0;
}