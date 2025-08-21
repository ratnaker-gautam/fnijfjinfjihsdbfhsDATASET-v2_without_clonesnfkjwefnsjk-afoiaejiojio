//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 4
#define MAX_VEHICLES 100
#define MAX_VELOCITY 50
#define MAX_ACCELERATION 10

typedef struct {
    int lane;
    int velocity;
    int acceleration;
    int next_vehicle;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int num_vehicles = 0;

void initialize_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].lane = 0;
        vehicles[i].velocity = 0;
        vehicles[i].acceleration = 0;
        vehicles[i].next_vehicle = -1;
        num_vehicles++;
    }
}

void update_vehicles() {
    for (int i = 0; i < num_vehicles; i++) {
        if (vehicles[i].velocity < MAX_VELOCITY) {
            vehicles[i].velocity += vehicles[i].acceleration;
        } else {
            vehicles[i].acceleration = 0;
        }

        if (vehicles[i].velocity > 0) {
            if (vehicles[i].next_vehicle == -1) {
                vehicles[i].next_vehicle = i + 1;
            } else {
                vehicles[i].next_vehicle = vehicles[vehicles[i].next_vehicle].next_vehicle;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_vehicles();

    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].acceleration = rand() % MAX_ACCELERATION;
    }

    while (num_vehicles > 0) {
        printf("Vehicles: %d\n", num_vehicles);
        update_vehicles();
        printf("Vehicles: %d\n", num_vehicles);
    }

    return 0;
}