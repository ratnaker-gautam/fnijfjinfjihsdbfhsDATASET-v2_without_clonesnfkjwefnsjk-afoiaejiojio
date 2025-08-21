//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_TIME 3600

typedef struct {
    int id;
    int speed;
    int position;
    int destination;
    int time_left;
} Car;

typedef struct {
    int length;
    int capacity;
    int cars_passed;
} Road;

int main() {
    srand(time(NULL));

    int num_roads = rand() % MAX_ROADS + 1;
    int num_cars = rand() % MAX_CARS + 1;

    Road roads[num_roads];
    Car cars[num_cars];

    for (int i = 0; i < num_roads; i++) {
        roads[i].length = rand() % MAX_TIME + 1;
        roads[i].capacity = rand() % MAX_CARS + 1;
        roads[i].cars_passed = 0;
    }

    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % 101;
        cars[i].position = 0;
        cars[i].destination = rand() % num_roads;
        cars[i].time_left = roads[cars[i].destination].length;
    }

    int current_time = 0;

    while (current_time < MAX_TIME) {
        for (int i = 0; i < num_cars; i++) {
            if (cars[i].time_left > 0 && cars[i].position < roads[cars[i].destination].length) {
                int distance_covered = cars[i].speed * (current_time - cars[i].time_left);
                cars[i].position += distance_covered;
                cars[i].time_left -= distance_covered;

                if (cars[i].position >= roads[cars[i].destination].length) {
                    roads[cars[i].destination].cars_passed++;
                    cars[i].time_left = 0;
                }
            }
        }

        current_time++;
    }

    for (int i = 0; i < num_roads; i++) {
        printf("Road %d: %d cars passed, capacity %d\n", i, roads[i].cars_passed, roads[i].capacity);
    }

    return 0;
}