//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_DISTANCE 100
#define MIN_DISTANCE 10

typedef struct vehicle {
    int id;
    int speed;
    int distance;
    int lane;
} vehicle;

vehicle vehicles[MAX_VEHICLES];

void initialize_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
        vehicles[i].distance = rand() % (MAX_DISTANCE - MIN_DISTANCE) + MIN_DISTANCE;
        vehicles[i].lane = rand() % 3;
    }
}

void update_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].distance -= vehicles[i].speed;
        if (vehicles[i].distance <= 0) {
            vehicles[i].distance = MAX_DISTANCE;
            vehicles[i].lane = rand() % 3;
        }
    }
}

void print_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("Vehicle %d: speed = %d, distance = %d, lane = %d\n", vehicles[i].id, vehicles[i].speed, vehicles[i].distance, vehicles[i].lane);
    }
}

int main() {
    srand(time(NULL));
    initialize_vehicles();

    for (int i = 0; i < 100; i++) {
        update_vehicles();
        print_vehicles();
    }

    return 0;
}