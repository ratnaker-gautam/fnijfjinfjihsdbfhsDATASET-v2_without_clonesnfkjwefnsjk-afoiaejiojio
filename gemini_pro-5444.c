//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define GRID_SIZE 100

struct car {
    int x, y;
    int speed;
};

int grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void init_cars(struct car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % GRID_SIZE;
        cars[i].y = rand() % GRID_SIZE;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }
}

void move_cars(struct car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        int new_x = cars[i].x + cars[i].speed;
        int new_y = cars[i].y + cars[i].speed;

        if (new_x >= GRID_SIZE) {
            new_x = 0;
        } else if (new_x < 0) {
            new_x = GRID_SIZE - 1;
        }

        if (new_y >= GRID_SIZE) {
            new_y = 0;
        } else if (new_y < 0) {
            new_y = GRID_SIZE - 1;
        }

        if (grid[new_x][new_y] == 0) {
            grid[cars[i].x][cars[i].y] = 0;
            grid[new_x][new_y] = 1;
            cars[i].x = new_x;
            cars[i].y = new_y;
        }
    }
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    struct car cars[NUM_CARS];

    init_grid();
    init_cars(cars);

    while (1) {
        move_cars(cars);
        print_grid();
        usleep(100000);
    }

    return 0;
}