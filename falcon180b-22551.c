//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_CARS 20
#define NUM_SECONDS 30
#define MAX_SPEED 10
#define MIN_SPEED 1

int roads[NUM_ROADS];
int num_cars[NUM_ROADS];
int car_speeds[NUM_ROADS][NUM_CARS];

void init() {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i] = 0;
        num_cars[i] = 0;
        for (int j = 0; j < NUM_CARS; j++) {
            car_speeds[i][j] = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        }
    }
}

void add_car(int road, int speed) {
    if (num_cars[road] < NUM_CARS) {
        car_speeds[road][num_cars[road]] = speed;
        num_cars[road]++;
    }
}

void move_cars() {
    for (int i = 0; i < NUM_ROADS; i++) {
        for (int j = 0; j < num_cars[i]; j++) {
            int car_speed = car_speeds[i][j];
            if (roads[i] == 0) {
                roads[i] = 1;
            }
            if (car_speed > 0) {
                roads[i] = 0;
                car_speeds[i][j] = car_speed - 1;
            } else {
                car_speeds[i][j] = car_speed + 1;
            }
        }
    }
}

void print_roads() {
    for (int i = 0; i < NUM_ROADS; i++) {
        if (roads[i] == 0) {
            printf("Road %d is clear\n", i + 1);
        } else {
            printf("Road %d is occupied\n", i + 1);
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    for (int i = 0; i < NUM_SECONDS; i++) {
        add_car(i % NUM_ROADS, rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED);
        move_cars();
        print_roads();
        sleep(1);
    }
    return 0;
}