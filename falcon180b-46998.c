//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 10
#define WAIT_TIME 100

int roads[NUM_ROADS];
int num_cars = 0;
int car_speeds[NUM_CARS];
int car_positions[NUM_CARS];
int car_destinations[NUM_CARS];
int car_waits[NUM_CARS];

void init() {
    srand(time(NULL));

    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i] = rand() % 100;
    }

    for (int i = 0; i < NUM_CARS; i++) {
        car_speeds[i] = rand() % 100;
        car_positions[i] = 0;
        car_destinations[i] = rand() % NUM_ROADS;
        car_waits[i] = 0;
    }
}

void car_move(int car_id) {
    int road_id = car_positions[car_id] % NUM_ROADS;
    int speed = car_speeds[car_id];
    int wait = car_waits[car_id];

    if (roads[road_id] >= speed) {
        roads[road_id] -= speed;
        car_positions[car_id] += speed;

        if (car_positions[car_id] >= car_destinations[car_id]) {
            car_positions[car_id] = car_destinations[car_id];
            car_waits[car_id] = WAIT_TIME;
        }
    } else {
        car_waits[car_id] += wait;
    }
}

void simulation() {
    init();

    while (1) {
        for (int i = 0; i < num_cars; i++) {
            car_move(i);
        }

        printf("Current traffic conditions:\n");
        for (int i = 0; i < NUM_ROADS; i++) {
            printf("Road %d: %d\n", i, roads[i]);
        }

        printf("\n");
        for (int i = 0; i < num_cars; i++) {
            printf("Car %d: Position %d, Destination %d, Speed %d, Wait %d\n", i, car_positions[i], car_destinations[i], car_speeds[i], car_waits[i]);
        }

        printf("\n");
    }
}

int main() {
    simulation();

    return 0;
}