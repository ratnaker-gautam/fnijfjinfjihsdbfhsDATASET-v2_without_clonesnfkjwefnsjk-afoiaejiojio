//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_TIME 1000

typedef struct {
    int id;
    int road;
    int speed;
    int direction;
    int time_left;
} Car;

typedef struct {
    int id;
    int length;
    int capacity;
    int cars_passed;
} Road;

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    int num_roads = 0;
    int num_cars = 0;

    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].length = rand() % 100 + 1;
        roads[i].capacity = rand() % 100 + 1;
        roads[i].cars_passed = 0;
        num_roads++;
    }

    for (int i = 0; i < MAX_CARS; i++) {
        Car car;
        car.id = i;
        car.road = -1;
        car.speed = rand() % 100 + 1;
        car.direction = rand() % 2;
        car.time_left = rand() % MAX_TIME + 1;
        cars[i] = car;
        num_cars++;
    }

    int current_time = 0;

    while (current_time < MAX_TIME) {
        for (int i = 0; i < num_cars; i++) {
            Car* car = &cars[i];

            if (car->road == -1) {
                // Find a road to enter
                int road_id = rand() % num_roads;
                Road* road = &roads[road_id];

                if (road->capacity > road->cars_passed) {
                    car->road = road_id;
                    car->time_left = rand() % MAX_TIME + 1;
                    road->cars_passed++;
                }
            } else {
                // Move along the road
                Road* road = &roads[car->road];

                if (car->direction == 0) {
                    // Going forward
                    if (car->time_left > 0) {
                        car->time_left--;
                        road->cars_passed++;
                    } else {
                        // Exit the road
                        car->road = -1;
                    }
                } else {
                    // Going backward
                    if (car->time_left > 0) {
                        car->time_left--;
                        road->cars_passed--;
                    } else {
                        // Exit the road
                        car->road = -1;
                    }
                }
            }
        }

        current_time++;
    }

    return 0;
}