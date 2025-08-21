//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define CAR_SPEED 5
#define ROAD_LENGTH 10

int roads[NUM_ROADS];
int cars[NUM_CARS];
int car_positions[NUM_CARS];
int car_speeds[NUM_CARS];
int num_cars_on_road[NUM_ROADS];

void init_roads() {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i] = 0;
        num_cars_on_road[i] = 0;
    }
}

void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i] = i;
        car_positions[i] = 0;
        car_speeds[i] = CAR_SPEED;
    }
}

void move_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        int road_index = cars[i] % NUM_ROADS;
        int position = car_positions[i];
        int speed = car_speeds[i];

        if (roads[road_index] == 0) {
            roads[road_index] = 1;
            num_cars_on_road[road_index]++;
        }

        if (position + speed <= ROAD_LENGTH) {
            car_positions[i] += speed;
        } else {
            car_positions[i] = 0;
            roads[road_index] = 0;
            num_cars_on_road[road_index]--;
        }
    }
}

int main() {
    srand(time(NULL));

    init_roads();
    init_cars();

    while (1) {
        system("clear");
        for (int i = 0; i < NUM_ROADS; i++) {
            printf("Road %d: ", i);
            for (int j = 0; j < ROAD_LENGTH; j++) {
                if (roads[i] == 1 && j < num_cars_on_road[i]) {
                    printf("C");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }
        move_cars();
        usleep(100000);
    }

    return 0;
}