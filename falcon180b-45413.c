//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_VEHICLES 100
#define SPEED_LIMIT 50
#define RED_LIGHT_DURATION 30
#define GREEN_LIGHT_DURATION 60

typedef struct {
    int id;
    int direction;
    int speed;
    int position;
    int waiting_time;
} vehicle_t;

typedef struct {
    int id;
    int green_light_duration;
    int red_light_duration;
} road_t;

int main() {
    srand(time(NULL));

    // initialize roads
    road_t roads[MAX_ROADS];
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].green_light_duration = GREEN_LIGHT_DURATION;
        roads[i].red_light_duration = RED_LIGHT_DURATION;
    }

    // initialize vehicles
    vehicle_t vehicles[MAX_VEHICLES];
    int num_vehicles = 0;

    // simulate traffic flow
    while (1) {
        for (int i = 0; i < MAX_ROADS; i++) {
            if (roads[i].green_light_duration > 0) {
                roads[i].green_light_duration--;
            } else if (roads[i].red_light_duration > 0) {
                roads[i].red_light_duration--;
            } else {
                roads[i].green_light_duration = GREEN_LIGHT_DURATION;
                roads[i].red_light_duration = RED_LIGHT_DURATION;
            }
        }

        for (int i = 0; i < num_vehicles; i++) {
            vehicle_t *vehicle = &vehicles[i];

            if (vehicle->direction == 1) {
                if (vehicle->position < MAX_ROADS - 1 && roads[vehicle->position + 1].green_light_duration > 0) {
                    vehicle->position++;
                    vehicle->waiting_time = 0;
                } else {
                    vehicle->waiting_time++;
                }
            } else {
                if (vehicle->position > 0 && roads[vehicle->position - 1].green_light_duration > 0) {
                    vehicle->position--;
                    vehicle->waiting_time = 0;
                } else {
                    vehicle->waiting_time++;
                }
            }

            if (vehicle->waiting_time >= SPEED_LIMIT) {
                vehicle->speed = 0;
            } else if (vehicle->speed < SPEED_LIMIT) {
                vehicle->speed++;
            }
        }
    }

    return 0;
}