//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100

// Define the structure for a road
typedef struct {
    int length;
    int speed_limit;
    int cars_passing;
} Road;

// Define the structure for a car
typedef struct {
    int speed;
    int position;
    int destination;
} Car;

int main() {
    srand(time(NULL));

    // Initialize the roads
    Road roads[MAX_ROADS];
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 1000 + 1;
        roads[i].speed_limit = rand() % 100 + 1;
        roads[i].cars_passing = 0;
    }

    // Initialize the cars
    Car cars[MAX_CARS];
    int num_cars = rand() % MAX_CARS + 1;
    for (int i = 0; i < num_cars; i++) {
        cars[i].speed = rand() % 100 + 1;
        cars[i].position = 0;
        cars[i].destination = rand() % MAX_ROADS;
    }

    // Simulate the traffic flow
    int total_cars_passed = 0;
    while (total_cars_passed < num_cars) {
        for (int i = 0; i < MAX_ROADS; i++) {
            if (roads[i].cars_passing < roads[i].speed_limit) {
                for (int j = 0; j < num_cars; j++) {
                    if (cars[j].destination == i && cars[j].position == 0) {
                        roads[i].cars_passing++;
                        cars[j].position = roads[i].length;
                        total_cars_passed++;
                        break;
                    }
                }
            }
        }
        for (int i = 0; i < num_cars; i++) {
            if (cars[i].position > 0) {
                cars[i].position--;
            }
        }
    }

    // Print the results
    printf("Total cars passed: %d\n", total_cars_passed);

    return 0;
}