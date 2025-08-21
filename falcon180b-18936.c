//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 500
#define MAX_TIME 100

struct road {
    int length;
    int speed_limit;
    int num_cars;
};

struct car {
    int speed;
    int location;
    int destination;
    int time_left;
};

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];
    int num_roads = 0;

    struct car cars[MAX_CARS];
    int num_cars = 0;

    int i, j;

    // Generate random roads
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].speed_limit = rand() % 100 + 1;
        roads[i].num_cars = 0;

        if (roads[i].length > 0 && roads[i].speed_limit > 0) {
            num_roads++;
        }
    }

    // Generate random cars
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % 100 + 1;
        cars[i].location = 0;
        cars[i].destination = rand() % num_roads + 1;
        cars[i].time_left = rand() % MAX_TIME + 1;

        if (cars[i].destination >= 0 && cars[i].destination < num_roads) {
            num_cars++;
        }
    }

    int current_time = 0;

    while (current_time < MAX_TIME) {
        // Move cars along the roads
        for (i = 0; i < num_cars; i++) {
            j = cars[i].destination;

            if (current_time == cars[i].time_left) {
                // Car has reached its destination
                cars[i].location = roads[j].length;
                cars[i].time_left = 0;
            } else if (roads[j].num_cars < roads[j].length) {
                // Car can move forward
                cars[i].location++;
                cars[i].time_left--;
            } else {
                // Car is stuck in traffic
                cars[i].time_left--;
            }
        }

        // Check for accidents
        for (i = 0; i < num_cars; i++) {
            if (cars[i].location == cars[i].destination && cars[i].time_left > 0) {
                // Car has caused an accident
                printf("Accident at road %d\n", cars[i].destination);
            }
        }

        current_time++;
    }

    return 0;
}