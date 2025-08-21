//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Define constants
#define ROAD_CAPACITY 1000
#define NUM_LANES 3
#define NUM_CARS 50

// Define data structures
typedef struct {
    int speed;
    int lane;
    int position;
} Car;

typedef struct {
    Car cars[NUM_CARS];
    int num_cars;
} Road;

// Initialize road with given number of cars
void init_road(Road *road, int num_cars) {
    road->num_cars = num_cars;
    for (int i = 0; i < num_cars; i++) {
        road->cars[i].speed = rand() % 101;
        road->cars[i].lane = rand() % NUM_LANES;
        road->cars[i].position = -road->cars[i].speed;
    }
}

// Move all cars on the road
void move_cars(Road *road) {
    for (int i = 0; i < road->num_cars; i++) {
        road->cars[i].position += road->cars[i].speed;
        if (road->cars[i].position >= ROAD_CAPACITY) {
            road->cars[i].position = 0;
        }
    }
}

// Print current state of the road
void print_road(Road *road) {
    printf("Current state of the road:\n");
    for (int i = 0; i < road->num_cars; i++) {
        printf("Car %d: Speed %d, Lane %d, Position %d\n", i, road->cars[i].speed, road->cars[i].lane, road->cars[i].position);
    }
}

// Main function
int main() {
    Road road;
    init_road(&road, NUM_CARS);

    int time = 0;
    while (time < 1000) {
        move_cars(&road);
        print_road(&road);
        time++;
    }

    return 0;
}