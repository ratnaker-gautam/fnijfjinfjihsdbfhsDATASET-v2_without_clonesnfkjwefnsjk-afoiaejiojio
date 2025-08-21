//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 4
#define MAX_SPEED 60
#define MIN_SPEED 0
#define VEHICLE_LENGTH 4
#define TICKS_PER_SECOND 10

typedef struct {
    int lane;
    int speed;
    int length;
    int position;
} Vehicle;

void init_vehicles(Vehicle *vehicles, int num_vehicles) {
    srand(time(0));
    for (int i = 0; i < num_vehicles; i++) {
        vehicles[i].lane = rand() % NUM_LANES;
        vehicles[i].speed = rand() % (MAX_SPEED + 1);
        vehicles[i].length = rand() % VEHICLE_LENGTH;
        vehicles[i].position = 0;
    }
}

void update_vehicles(Vehicle *vehicles, int num_vehicles) {
    for (int i = 0; i < num_vehicles; i++) {
        if (vehicles[i].position < vehicles[i].length) {
            vehicles[i].position++;
        } else {
            vehicles[i].position = 0;
        }
        vehicles[i].speed = vehicles[i].speed > MIN_SPEED? vehicles[i].speed : MIN_SPEED;
        vehicles[i].speed = vehicles[i].speed < MAX_SPEED? vehicles[i].speed : MAX_SPEED;
    }
}

int main() {
    Vehicle vehicles[100];
    int num_vehicles = 100;
    init_vehicles(vehicles, num_vehicles);

    printf("Vehicle data:\n");
    for (int i = 0; i < num_vehicles; i++) {
        printf("Lane: %d, Speed: %d, Length: %d, Position: %d\n", vehicles[i].lane, vehicles[i].speed, vehicles[i].length, vehicles[i].position);
    }

    while (1) {
        update_vehicles(vehicles, num_vehicles);
        printf("Updated vehicle data:\n");
        for (int i = 0; i < num_vehicles; i++) {
            printf("Lane: %d, Speed: %d, Length: %d, Position: %d\n", vehicles[i].lane, vehicles[i].speed, vehicles[i].length, vehicles[i].position);
        }
        usleep(TICKS_PER_SECOND * 1000);
    }

    return 0;
}