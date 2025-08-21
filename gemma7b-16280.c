//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define NUM_LANES 3
#define MAX_SPEED 10

typedef struct Vehicle {
    int lane;
    int position;
    int speed;
    int direction;
} Vehicle;

Vehicle vehicles[100];

void update_vehicle_positions() {
    for (int i = 0; i < 100; i++) {
        vehicles[i].position += vehicles[i].speed * vehicles[i].direction * 0.01;
    }
}

void simulate_traffic_flow() {
    update_vehicle_positions();

    for (int i = 0; i < 100; i++) {
        if (vehicles[i].speed > MAX_SPEED) {
            vehicles[i].speed = MAX_SPEED;
        }

        if (vehicles[i].position > NUM_LANES * 10) {
            vehicles[i].direction = -1;
        } else if (vehicles[i].position < 0) {
            vehicles[i].direction = 1;
        }
    }
}

int main() {
    // Initialize vehicles
    for (int i = 0; i < 100; i++) {
        vehicles[i].lane = rand() % NUM_LANES;
        vehicles[i].position = rand() % (NUM_LANES * 10);
        vehicles[i].speed = rand() % MAX_SPEED;
        vehicles[i].direction = rand() % 2;
    }

    // Simulate traffic flow
    simulate_traffic_flow();

    // Print vehicle positions
    for (int i = 0; i < 100; i++) {
        printf("Vehicle %d is in lane %d, position %d, speed %d\n", i, vehicles[i].lane, vehicles[i].position, vehicles[i].speed);
    }

    return 0;
}