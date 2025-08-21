//Code Llama-13B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 10
#define MAX_SPEED 100
#define MAX_DISTANCE 1000

typedef struct {
    int id;
    int speed;
    int direction;
} Vehicle;

void print_vehicle_info(Vehicle* vehicle) {
    printf("Vehicle %d: speed = %d, direction = %d\n", vehicle->id, vehicle->speed, vehicle->direction);
}

void move_vehicle(Vehicle* vehicle) {
    vehicle->speed = rand() % MAX_SPEED;
    vehicle->direction = rand() % 360;
}

void simulate_vehicle(Vehicle* vehicle) {
    while (1) {
        move_vehicle(vehicle);
        print_vehicle_info(vehicle);
        sleep(1);
    }
}

int main() {
    srand(time(NULL));

    Vehicle vehicles[MAX_VEHICLES];

    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].speed = 0;
        vehicles[i].direction = 0;
    }

    for (int i = 0; i < MAX_VEHICLES; i++) {
        simulate_vehicle(&vehicles[i]);
    }

    return 0;
}