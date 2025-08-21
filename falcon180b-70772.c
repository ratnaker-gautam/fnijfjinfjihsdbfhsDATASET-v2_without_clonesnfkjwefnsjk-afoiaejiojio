//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_ROADS 100
#define MAX_CARS 100
#define MAX_ROAD_LENGTH 100
#define MAX_CAR_SPEED 10

struct road {
    int length;
    int speed_limit;
};

struct car {
    int speed;
    int position;
    int destination;
};

int main() {
    srand(time(NULL));

    // Initialize roads
    struct road roads[MAX_ROADS];
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % MAX_ROAD_LENGTH + 1;
        roads[i].speed_limit = rand() % MAX_CAR_SPEED + 1;
    }

    // Initialize cars
    struct car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % MAX_CAR_SPEED + 1;
        cars[i].position = 0;
        cars[i].destination = rand() % MAX_ROADS;
    }

    // Simulate traffic flow
    while (1) {
        for (int i = 0; i < MAX_CARS; i++) {
            int road_index = cars[i].destination;
            int road_length = roads[road_index].length;
            int road_speed_limit = roads[road_index].speed_limit;

            if (cars[i].position == road_length) {
                // Car has reached its destination
                cars[i].destination = rand() % MAX_ROADS;
                cars[i].position = 0;
            } else {
                // Car is still on the road
                cars[i].position++;

                if (cars[i].speed > road_speed_limit) {
                    // Car is speeding
                    cars[i].speed = road_speed_limit;
                }
            }
        }
    }

    return 0;
}