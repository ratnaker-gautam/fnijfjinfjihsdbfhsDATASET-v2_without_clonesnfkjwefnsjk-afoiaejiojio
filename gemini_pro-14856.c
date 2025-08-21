//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_DISTANCE 100
#define MIN_DISTANCE 10

typedef struct {
    int id;
    int speed;
    int distance;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];

void initialize_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        vehicles[i].distance = rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
    }
}

void update_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].distance += vehicles[i].speed;
        if (vehicles[i].distance >= MAX_DISTANCE) {
            vehicles[i].distance = 0;
        }
    }
}

void print_vehicles() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("Vehicle %d: speed = %d, distance = %d\n", vehicles[i].id, vehicles[i].speed, vehicles[i].distance);
    }
}

int main() {
    srand(time(NULL));
    initialize_vehicles();
    for (int i = 0; i < 10; i++) {
        update_vehicles();
        print_vehicles();
    }
    return 0;
}