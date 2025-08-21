//Code Llama-13B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAX_VEHICLES 100

typedef struct {
    int x, y;
} Coordinates;

typedef struct {
    int id;
    Coordinates position;
    int speed;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int num_vehicles = 0;

void move_vehicles(int time_step) {
    for (int i = 0; i < num_vehicles; i++) {
        Vehicle *vehicle = &vehicles[i];
        vehicle->position.x += vehicle->speed * time_step;
    }
}

void add_vehicle(int x, int y, int speed) {
    if (num_vehicles < MAX_VEHICLES) {
        Vehicle *vehicle = &vehicles[num_vehicles];
        vehicle->id = num_vehicles;
        vehicle->position.x = x;
        vehicle->position.y = y;
        vehicle->speed = speed;
        num_vehicles++;
    }
}

void remove_vehicle(int id) {
    if (id >= 0 && id < num_vehicles) {
        Vehicle *vehicle = &vehicles[id];
        *vehicle = vehicles[num_vehicles - 1];
        num_vehicles--;
    }
}

int main() {
    add_vehicle(10, 10, 10);
    add_vehicle(20, 20, 20);
    add_vehicle(30, 30, 30);
    add_vehicle(40, 40, 40);
    add_vehicle(50, 50, 50);
    add_vehicle(60, 60, 60);
    add_vehicle(70, 70, 70);
    add_vehicle(80, 80, 80);
    add_vehicle(90, 90, 90);

    for (int i = 0; i < 1000; i++) {
        move_vehicles(1);
        printf("Vehicle %d at (%d, %d)\n", vehicles[0].id, vehicles[0].position.x, vehicles[0].position.y);
        printf("Vehicle %d at (%d, %d)\n", vehicles[1].id, vehicles[1].position.x, vehicles[1].position.y);
        printf("Vehicle %d at (%d, %d)\n", vehicles[2].id, vehicles[2].position.x, vehicles[2].position.y);
        printf("Vehicle %d at (%d, %d)\n", vehicles[3].id, vehicles[3].position.x, vehicles[3].position.y);
        printf("Vehicle %d at (%d, %d)\n", vehicles[4].id, vehicles[4].position.x, vehicles[4].position.y);
        printf("Vehicle %d at (%d, %d)\n", vehicles[5].id, vehicles[5].position.x, vehicles[5].position.y);
        printf("Vehicle %d at (%d, %d)\n", vehicles[6].id, vehicles[6].position.x, vehicles[6].position.y);
        printf("Vehicle %d at (%d, %d)\n", vehicles[7].id, vehicles[7].position.x, vehicles[7].position.y);
        printf("Vehicle %d at (%d, %d)\n", vehicles[8].id, vehicles[8].position.x, vehicles[8].position.y);
        printf("Vehicle %d at (%d, %d)\n", vehicles[9].id, vehicles[9].position.x, vehicles[9].position.y);
        printf("-----------------------------\n");
    }

    remove_vehicle(5);
    printf("Vehicle %d removed\n", vehicles[5].id);

    return 0;
}