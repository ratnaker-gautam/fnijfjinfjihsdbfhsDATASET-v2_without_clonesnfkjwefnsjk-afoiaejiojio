//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MIN_SPEED 10
#define MAX_SPEED 100

typedef struct {
    int id;
    int speed;
    int x;
    int y;
} Vehicle;

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int num_vehicles = 0;
    srand(time(NULL));

    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
        vehicles[i].x = rand() % (1000 - 1) + 1;
        vehicles[i].y = rand() % (1000 - 1) + 1;
        num_vehicles++;
    }

    while (num_vehicles > 0) {
        Vehicle *prev_vehicle = NULL;
        Vehicle *current_vehicle = vehicles;

        for (int i = 0; i < num_vehicles; i++) {
            int collision = 0;
            Vehicle *next_vehicle = current_vehicle + 1;

            while (next_vehicle < vehicles + num_vehicles) {
                if (current_vehicle->x == next_vehicle->x && current_vehicle->y == next_vehicle->y) {
                    collision = 1;
                    break;
                }
                next_vehicle++;
            }

            if (!collision) {
                if (prev_vehicle == NULL) {
                    printf("Vehicle %d enters the intersection.\n", current_vehicle->id);
                    current_vehicle->x += current_vehicle->speed;
                    num_vehicles--;
                } else {
                    printf("Vehicle %d collides with vehicle %d.\n", current_vehicle->id, prev_vehicle->id);
                    current_vehicle->x -= current_vehicle->speed;
                    prev_vehicle->x += prev_vehicle->speed;
                    current_vehicle->speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
                    prev_vehicle->speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
                    num_vehicles -= 2;
                }
            }

            prev_vehicle = current_vehicle;
            current_vehicle = next_vehicle;
        }
    }

    return 0;
}