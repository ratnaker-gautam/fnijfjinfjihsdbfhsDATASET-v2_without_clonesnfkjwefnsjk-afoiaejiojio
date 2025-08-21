//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define MAX_VEHICLES 10
#define EMPTY ' '
#define CAR 'C'

typedef struct {
    int x;
    int y;
} Vehicle;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]);
void printGrid(char grid[GRID_SIZE][GRID_SIZE]);
int canMove(char grid[GRID_SIZE][GRID_SIZE], Vehicle *car, int newX, int newY);
void moveVehicle(char grid[GRID_SIZE][GRID_SIZE], Vehicle *car, int newX, int newY);
void simulateTraffic(char grid[GRID_SIZE][GRID_SIZE], Vehicle vehicles[], int numVehicles, int step);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Vehicle vehicles[MAX_VEHICLES];
    int numVehicles = 0;

    srand(time(NULL));
    initializeGrid(grid);

    // Randomly place vehicles on the grid
    for (int i = 0; i < MAX_VEHICLES; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (grid[x][y] == EMPTY) {
            vehicles[numVehicles].x = x;
            vehicles[numVehicles].y = y;
            grid[x][y] = CAR;
            numVehicles++;
        }
    }

    printf("Initial grid:\n");
    printGrid(grid);
    
    int steps = 10; // Number of simulation steps
    simulateTraffic(grid, vehicles, numVehicles, steps);

    return 0;
}

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int canMove(char grid[GRID_SIZE][GRID_SIZE], Vehicle *car, int newX, int newY) {
    return newX >= 0 && newX < GRID_SIZE && newY >= 0 && newY < GRID_SIZE && grid[newX][newY] == EMPTY;
}

void moveVehicle(char grid[GRID_SIZE][GRID_SIZE], Vehicle *car, int newX, int newY) {
    grid[car->x][car->y] = EMPTY; // Clear the current position
    car->x = newX;
    car->y = newY;
    grid[newX][newY] = CAR; // Move to the new position
}

void simulateTraffic(char grid[GRID_SIZE][GRID_SIZE], Vehicle vehicles[], int numVehicles, int step) {
    if (step == 0) {
        return; // Base case: stop when no more steps remain
    }

    for (int i = 0; i < numVehicles; i++) {
        int direction = rand() % 4;
        int newX = vehicles[i].x;
        int newY = vehicles[i].y;

        // Randomly choose a direction to move
        switch(direction) {
            case 0: newX--; break; // Move up
            case 1: newX++; break; // Move down
            case 2: newY--; break; // Move left
            case 3: newY++; break; // Move right
        }

        if (canMove(grid, &vehicles[i], newX, newY)) {
            moveVehicle(grid, &vehicles[i], newX, newY);
        }
    }

    printf("Grid after step %d:\n", 10 - step + 1);
    printGrid(grid);
    simulateTraffic(grid, vehicles, numVehicles, step - 1); // Recursive call for next step
}