//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define NUM_CARS 50
#define DELAY 200

void init_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void move_cars(int grid[ROWS][COLS], int num_cars, int delay) {
    srand(time(0));
    int directions[4] = {0, 1, 0, -1};

    for (int i = 0; i < num_cars; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        grid[x][y] = 1;

        while (1) {
            int dir = rand() % 4;
            int nx = x + directions[dir];
            int ny = y + directions[(dir + 1) % 4];

            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && grid[nx][ny] == 0) {
                grid[x][y] = 0;
                grid[nx][ny] = 1;
                x = nx;
                y = ny;
            } else {
                break;
            }

            usleep(delay);
        }
    }
}

int main() {
    int grid[ROWS][COLS] = {0};
    init_grid(grid);

    move_cars(grid, NUM_CARS, DELAY);

    print_grid(grid);

    return 0;
}