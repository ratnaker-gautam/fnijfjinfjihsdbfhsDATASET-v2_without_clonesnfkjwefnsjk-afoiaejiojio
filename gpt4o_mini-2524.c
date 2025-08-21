//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SAFE_DISTANCE 5
#define CRASH_DISTANCE 2
#define SIMULATION_DURATION 20

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int speed;
    bool isMoving;
} Vehicle;

void initializeVehicle(Vehicle *v, int x, int y, int speed) {
    v->position.x = x;
    v->position.y = y;
    v->speed = speed;
    v->isMoving = false;
}

void moveVehicle(Vehicle *v) {
    if (v->isMoving) {
        v->position.x += v->speed;
        v->position.y += v->speed;
        printf("Vehicle moved to (%d, %d)\n", v->position.x, v->position.y);
    }
}

int calculateDistance(Position a, Position b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool detectThreat(Position vehiclePos, Position threatPos) {
    int distance = calculateDistance(vehiclePos, threatPos);
    return distance < SAFE_DISTANCE;
}

void performAction(Vehicle *v, Position threats[], int threatCount) {
    for (int i = 0; i < threatCount; i++) {
        if (detectThreat(v->position, threats[i])) {
            printf("Threat detected at (%d, %d)! Immediate action required.\n", threats[i].x, threats[i].y);
            if (calculateDistance(v->position, threats[i]) < CRASH_DISTANCE) {
                printf("CRITICAL WARNING: Collision Imminent at (%d, %d). Stopping vehicle!\n", threats[i].x, threats[i].y);
                v->isMoving = false;
                return;
            } else {
                printf("Taking evasive action away from threat at (%d, %d).\n", threats[i].x, threats[i].y);
                v->speed = -v->speed; // Reverse direction
                return;
            }
        }
    }
    v->isMoving = true; // Move normally if no threats
}

void simulate(Vehicle *v, Position threats[], int threatCount) {
    for (int i = 0; i < SIMULATION_DURATION; i++) {
        printf("Simulation Time: %d seconds\n", i);
        performAction(v, threats, threatCount);
        moveVehicle(v);
        printf("\n");
        sleep(1); // Simulates a delay for each tick of the simulation
    }
}

int main() {
    Vehicle myVehicle;
    Position threats[3]; // Simulating 3 threats

    // Initialize vehicle
    initializeVehicle(&myVehicle, 0, 0, 1);
    
    // Initialize threats at random locations
    srand(time(NULL));
    for (int i = 0; i < 3; i++) {
        threats[i].x = rand() % 10;
        threats[i].y = rand() % 10;
        printf("Initialized threat at (%d, %d)\n", threats[i].x, threats[i].y);
    }

    // Start simulation
    simulate(&myVehicle, threats, 3);
    
    return 0;
}