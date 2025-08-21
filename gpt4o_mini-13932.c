//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_VEHICLES 10
#define GRID_WIDTH 20
#define GRID_HEIGHT 10

typedef struct {
    int id;
    int x;
    int y;
    char direction;  // N, E, S, W
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicleCount = 0;

void initialize();
void placeVehicle(int id);
void printGrid();
void moveVehicle(int id);
bool isPositionValid(int x, int y);
void randomDirection(Vehicle* vehicle);
void simulate();

int main() {
    srand(time(NULL));  // Seed the random number generator
    initialize();
    simulate();
    return 0;
}

void initialize() {
    printf("Initializing remote control vehicle simulation...\n");
    for (int i = 0; i < MAX_VEHICLES; i++) {
        placeVehicle(i);
    }
    printGrid();
}

void placeVehicle(int id) {
    Vehicle v;
    v.id = id;
    v.x = rand() % GRID_WIDTH;
    v.y = rand() % GRID_HEIGHT;
    v.direction = 'N';  // Start facing North
    vehicles[vehicleCount++] = v;
}

void printGrid() {
    char grid[GRID_HEIGHT][GRID_WIDTH];

    // Initialize grid with '.'
    for (int i = 0; i < GRID_HEIGHT; i++)
        for (int j = 0; j < GRID_WIDTH; j++)
            grid[i][j] = '.';

    // Place vehicles in the grid
    for (int i = 0; i < vehicleCount; i++) {
        Vehicle v = vehicles[i];
        grid[v.y][v.x] = 'A' + v.id;  // Use letters A, B, C, etc. for vehicles
    }

    // Print grid
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void moveVehicle(int id) {
    Vehicle* v = &vehicles[id];
    int oldX = v->x;
    int oldY = v->y;

    randomDirection(v);

    // Move based on direction
    switch (v->direction) {
        case 'N': v->y--; break;
        case 'E': v->x++; break;
        case 'S': v->y++; break;
        case 'W': v->x--; break;
    }

    // Check bounds
    if (!isPositionValid(v->x, v->y)) {
        // Reset to old position if out of bounds
        v->x = oldX;
        v->y = oldY;
    }
}

bool isPositionValid(int x, int y) {
    return (x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT);
}

void randomDirection(Vehicle* vehicle) {
    int randomValue = rand() % 4;
    switch (randomValue) {
        case 0: vehicle->direction = 'N'; break; // North
        case 1: vehicle->direction = 'E'; break; // East
        case 2: vehicle->direction = 'S'; break; // South
        case 3: vehicle->direction = 'W'; break; // West
    }
}

void simulate() {
    for (int step = 0; step < 10; step++) {
        printf("\nStep %d:\n", step + 1);
        for (int i = 0; i < vehicleCount; i++) {
            moveVehicle(i);
        }
        printGrid();
        sleep(1);  // Pause for a second
    }
}