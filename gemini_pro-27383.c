//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define NUM_VEHICLES 100

typedef struct {
    int x;
    int y;
    int speed;
    int direction; // 0 = up, 1 = right, 2 = down, 3 = left
} vehicle;

int grid[GRID_SIZE][GRID_SIZE];
vehicle vehicles[NUM_VEHICLES];

void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void init_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x = rand() % GRID_SIZE;
        vehicles[i].y = rand() % GRID_SIZE;
        vehicles[i].speed = rand() % 5 + 1;
        vehicles[i].direction = rand() % 4;
    }
}

void update_grid() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        grid[vehicles[i].x][vehicles[i].y] = 0;
    }

    for (int i = 0; i < NUM_VEHICLES; i++) {
        switch (vehicles[i].direction) {
            case 0: // up
                vehicles[i].y -= vehicles[i].speed;
                if (vehicles[i].y < 0) {
                    vehicles[i].y = GRID_SIZE - 1;
                }
                break;
            case 1: // right
                vehicles[i].x += vehicles[i].speed;
                if (vehicles[i].x >= GRID_SIZE) {
                    vehicles[i].x = 0;
                }
                break;
            case 2: // down
                vehicles[i].y += vehicles[i].speed;
                if (vehicles[i].y >= GRID_SIZE) {
                    vehicles[i].y = 0;
                }
                break;
            case 3: // left
                vehicles[i].x -= vehicles[i].speed;
                if (vehicles[i].x < 0) {
                    vehicles[i].x = GRID_SIZE - 1;
                }
                break;
        }

        grid[vehicles[i].x][vehicles[i].y] = 1;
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

    init_grid();
    init_vehicles();

    while (1) {
        update_grid();
        print_grid();
    }

    return 0;
}