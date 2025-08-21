//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define GRID_SIZE 10
#define MAX_VEHICLES 5

typedef struct {
    int x;
    int y;
    char symbol;
} Vehicle;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';  // Empty space
        }
    }
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void placeVehicles(char grid[GRID_SIZE][GRID_SIZE], Vehicle vehicles[], int count) {
    for (int i = 0; i < count; i++) {
        do {
            vehicles[i].x = rand() % GRID_SIZE;
            vehicles[i].y = rand() % GRID_SIZE;
        } while (grid[vehicles[i].x][vehicles[i].y] != '.');
        
        vehicles[i].symbol = 'A' + i; // Symbol from 'A'
        grid[vehicles[i].x][vehicles[i].y] = vehicles[i].symbol;
    }
}

void moveVehicle(char grid[GRID_SIZE][GRID_SIZE], Vehicle *vehicle) {
    grid[vehicle->x][vehicle->y] = '.'; // Clear current position
    
    // Randomly determine direction to move
    int direction = rand() % 4;
    switch (direction) {
        case 0: // Up
            if (vehicle->x > 0) vehicle->x--;
            break;
        case 1: // Down
            if (vehicle->x < GRID_SIZE - 1) vehicle->x++;
            break;
        case 2: // Left
            if (vehicle->y > 0) vehicle->y--;
            break;
        case 3: // Right
            if (vehicle->y < GRID_SIZE - 1) vehicle->y++;
            break;
    }
    
    // Update the grid with new position
    grid[vehicle->x][vehicle->y] = vehicle->symbol;
}

void clearGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] != '.') {
                grid[i][j] = '.';
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Initialize random seed
    char grid[GRID_SIZE][GRID_SIZE];
    Vehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 3; // Number of vehicles

    initializeGrid(grid);
    placeVehicles(grid, vehicles, vehicleCount);

    while (1) {
        printGrid(grid);
        printf("Moving Vehicles...\n");

        for (int i = 0; i < vehicleCount; i++) {
            moveVehicle(grid, &vehicles[i]);
        }

        usleep(500000); // Delay for half a second
        clearGrid(grid);
        placeVehicles(grid, vehicles, vehicleCount);
    }

    return 0;
}