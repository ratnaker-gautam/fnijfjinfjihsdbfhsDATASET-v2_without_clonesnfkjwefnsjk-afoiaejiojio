//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 10
#define NUM_CARS 5

typedef struct {
    int x;
    int y;
} Car;

Car cars[NUM_CARS];

void initializeCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % GRID_SIZE;
        cars[i].y = rand() % GRID_SIZE;
    }
}

void displayGrid() {
    char grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }

    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].x >= 0 && cars[i].x < GRID_SIZE && cars[i].y >= 0 && cars[i].y < GRID_SIZE) {
            grid[cars[i].y][cars[i].x] = 'C';
        }
    }

    printf("\nGrid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void moveCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        int direction = rand() % 4; // Up, Down, Left, Right
        switch (direction) {
            case 0: // Up
                if (cars[i].y > 0) cars[i].y--;
                break;
            case 1: // Down
                if (cars[i].y < GRID_SIZE - 1) cars[i].y++;
                break;
            case 2: // Left
                if (cars[i].x > 0) cars[i].x--;
                break;
            case 3: // Right
                if (cars[i].x < GRID_SIZE - 1) cars[i].x++;
                break;
        }
    }
}

int main() {
    srand(time(0)); // Seed random number generator
    initializeCars();
    while (1) {
        displayGrid();
        moveCars();
        sleep(1); // Delay for 1 second between each time step
    }
    return 0;
}