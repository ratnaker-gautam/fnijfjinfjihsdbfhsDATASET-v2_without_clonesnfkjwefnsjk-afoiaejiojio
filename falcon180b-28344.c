//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define MAX_DELAY 5

// Struct for a road
typedef struct {
    int length;
    int speed_limit;
    int num_lanes;
} Road;

// Struct for a car
typedef struct {
    int id;
    int position;
    int speed;
    int delay;
} Car;

// Function to initialize roads
void init_roads(Road roads[]) {
    int i;
    for(i=0; i<NUM_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].speed_limit = rand() % 101;
        roads[i].num_lanes = rand() % 3 + 1;
    }
}

// Function to initialize cars
void init_cars(Car cars[]) {
    int i;
    for(i=0; i<NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = rand() % 101;
        cars[i].delay = rand() % MAX_DELAY;
    }
}

// Function to update car positions
void update_car_positions(Road roads[], Car cars[]) {
    int i;
    for(i=0; i<NUM_CARS; i++) {
        cars[i].position += cars[i].speed;
        if(cars[i].position >= roads[cars[i].id % NUM_ROADS].length) {
            cars[i].position = 0;
        }
    }
}

// Function to check for collisions
void check_collisions(Car cars[]) {
    int i, j;
    for(i=0; i<NUM_CARS; i++) {
        for(j=i+1; j<NUM_CARS; j++) {
            if(cars[i].id == cars[j].id && cars[i].position < cars[j].position) {
                printf("Collision between car %d and %d\n", i, j);
                exit(0);
            }
        }
    }
}

// Function to simulate traffic flow
void traffic_simulation(Road roads[], Car cars[]) {
    int i;
    srand(time(NULL));
    init_roads(roads);
    init_cars(cars);

    while(1) {
        update_car_positions(roads, cars);
        check_collisions(cars);
    }
}

int main() {
    Road roads[NUM_ROADS];
    Car cars[NUM_CARS];

    traffic_simulation(roads, cars);

    return 0;
}