//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define MAX_SPEED 5

typedef struct {
    int x, y;
    int speed;
    int direction; // 0: up, 1: right, 2: down, 3: left
} Car;

Car cars[100];
int grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void init_cars() {
    for (int i = 0; i < 100; i++) {
        cars[i].x = rand() % GRID_SIZE;
        cars[i].y = rand() % GRID_SIZE;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].direction = rand() % 4;
    }
}

void move_cars() {
    for (int i = 0; i < 100; i++) {
        switch (cars[i].direction) {
            case 0: // up
                if (cars[i].y > 0) {
                    cars[i].y--;
                } else {
                    cars[i].direction = 2;
                }
                break;
            case 1: // right
                if (cars[i].x < GRID_SIZE - 1) {
                    cars[i].x++;
                } else {
                    cars[i].direction = 3;
                }
                break;
            case 2: // down
                if (cars[i].y < GRID_SIZE - 1) {
                    cars[i].y++;
                } else {
                    cars[i].direction = 0;
                }
                break;
            case 3: // left
                if (cars[i].x > 0) {
                    cars[i].x--;
                } else {
                    cars[i].direction = 1;
                }
                break;
        }
    }
}

void update_grid() {
    for (int i = 0; i < 100; i++) {
        grid[cars[i].y][cars[i].x] = cars[i].speed;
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
    init_cars();

    while (1) {
        move_cars();
        update_grid();
        print_grid();
        sleep(1);
    }

    return 0;
}