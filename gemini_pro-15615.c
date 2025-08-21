//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_VEHICLES 100
#define NUM_LANES 3
#define SPEED_LIMIT 100

typedef struct {
    int x;
    int y;
    int speed;
    int lane;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];

void initializeVehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x = rand() % 1000;
        vehicles[i].y = rand() % 1000;
        vehicles[i].speed = rand() % SPEED_LIMIT;
        vehicles[i].lane = rand() % NUM_LANES;
    }
}

void moveVehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x += vehicles[i].speed;
        if (vehicles[i].x > 1000) {
            vehicles[i].x = 0;
        }
    }
}

void checkCollisions() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        for (int j = i + 1; j < NUM_VEHICLES; j++) {
            if (vehicles[i].x == vehicles[j].x && vehicles[i].y == vehicles[j].y) {
                printf("Collision between vehicles %d and %d\n", i, j);
            }
        }
    }
}

void displayVehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        printf("Vehicle %d: (%d, %d, %d, %d)\n", i, vehicles[i].x, vehicles[i].y, vehicles[i].speed, vehicles[i].lane);
    }
}

int main() {
    srand(time(NULL));
    initializeVehicles();

    for (int i = 0; i < 1000; i++) {
        moveVehicles();
        checkCollisions();
        displayVehicles();
    }

    return 0;
}