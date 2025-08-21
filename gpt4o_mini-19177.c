//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_VEHICLES 20

typedef enum {CAR, BUS, TRUCK} VehicleType;

typedef struct {
    VehicleType type;
    int x;
    int y;
    char shape;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicleCount = 0;

char getShape(VehicleType type) {
    switch (type) {
        case CAR: return 'C';
        case BUS: return 'B';
        case TRUCK: return 'T';
    }
    return ' ';
}

void addVehicle(VehicleType type) {
    if (vehicleCount < MAX_VEHICLES) {
        vehicles[vehicleCount].type = type;
        vehicles[vehicleCount].x = rand() % WIDTH;
        vehicles[vehicleCount].y = rand() % HEIGHT;
        vehicles[vehicleCount].shape = getShape(type);
        vehicleCount++;
    }
}

void moveVehicle(Vehicle *vehicle) {
    int direction = rand() % 4; // 0: up, 1: down, 2: left, 3: right
    switch (direction) {
        case 0: vehicle->y = (vehicle->y - 1 + HEIGHT) % HEIGHT; break;
        case 1: vehicle->y = (vehicle->y + 1) % HEIGHT; break;
        case 2: vehicle->x = (vehicle->x - 1 + WIDTH) % WIDTH; break;
        case 3: vehicle->x = (vehicle->x + 1) % WIDTH; break;
    }
}

void printGrid() {
    char grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = '.';
        }
    }

    for (int i = 0; i < vehicleCount; i++) {
        Vehicle v = vehicles[i];
        grid[v.y][v.x] = v.shape;
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void shapeShift() {
    for (int i = 0; i < vehicleCount; i++) {
        vehicles[i].shape = getShape(rand() % 3); // Randomly change vehicle type
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_VEHICLES; i++) {
        addVehicle(rand() % 3);
    }

    while (1) {
        printf("\033[H\033[J"); // Clear the screen
        printGrid();
        for (int i = 0; i < vehicleCount; i++) {
            moveVehicle(&vehicles[i]);
        }
        shapeShift();
        usleep(500000); // 0.5 seconds delay
    }

    return 0;
}