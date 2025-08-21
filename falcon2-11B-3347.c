//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VEHICLES 100
#define MAX_ROADS 10
#define MAX_STEPS 10000

typedef struct {
    int id;
    int road;
    int position;
    int speed;
    int direction;
} vehicle_t;

typedef struct {
    int id;
    int road;
    int position;
    int speed;
} road_t;

vehicle_t vehicles[MAX_VEHICLES];
road_t roads[MAX_ROADS];

int main() {
    // Initialize vehicles and roads
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].road = -1;
        vehicles[i].position = 0;
        vehicles[i].speed = 0;
        vehicles[i].direction = 0;
    }

    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].road = -1;
        roads[i].position = 0;
        roads[i].speed = 0;
    }

    // Main simulation loop
    for (int step = 0; step < MAX_STEPS; step++) {
        // Process vehicles
        for (int i = 0; i < MAX_VEHICLES; i++) {
            if (vehicles[i].road!= -1 && vehicles[i].position == roads[vehicles[i].road].position) {
                if (vehicles[i].direction == 0) {
                    if (roads[vehicles[i].road].speed == 0) {
                        roads[vehicles[i].road].speed = vehicles[i].speed;
                        vehicles[i].speed = 0;
                    } else {
                        vehicles[i].position += vehicles[i].speed;
                        vehicles[i].speed = 0;
                    }
                } else {
                    if (roads[vehicles[i].road].speed == 0) {
                        roads[vehicles[i].road].speed = -vehicles[i].speed;
                        vehicles[i].speed = 0;
                    } else {
                        vehicles[i].position -= vehicles[i].speed;
                        vehicles[i].speed = 0;
                    }
                }
            }
        }

        // Process roads
        for (int i = 0; i < MAX_ROADS; i++) {
            if (roads[i].speed!= 0) {
                roads[i].position += roads[i].speed;
                roads[i].speed = 0;
            }
        }
    }

    return 0;
}