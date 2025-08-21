//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_VEHICLES 100

typedef struct {
    int x, y;
    int speed;
    int direction; // 0 = up, 1 = right, 2 = down, 3 = left
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void init_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].x = rand() % GRID_SIZE;
        vehicles[i].y = rand() % GRID_SIZE;
        vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        vehicles[i].direction = rand() % 4;
    }
}

void update_grid() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        grid[vehicles[i].x][vehicles[i].y] = 0;
    }

    for (int i = 0; i < MAX_VEHICLES; i++) {
        switch (vehicles[i].direction) {
            case 0:
                vehicles[i].y -= vehicles[i].speed;
                break;
            case 1:
                vehicles[i].x += vehicles[i].speed;
                break;
            case 2:
                vehicles[i].y += vehicles[i].speed;
                break;
            case 3:
                vehicles[i].x -= vehicles[i].speed;
                break;
        }

        if (vehicles[i].x < 0 || vehicles[i].x >= GRID_SIZE || vehicles[i].y < 0 || vehicles[i].y >= GRID_SIZE) {
            vehicles[i].direction = rand() % 4;
        }

        grid[vehicles[i].x][vehicles[i].y] = 1;
    }
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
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
        usleep(100000);
    }

    return 0;
}