//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 100
#define MAX_ROAD_LENGTH 100
#define MAX_CAR_SPEED 100

// Define the structure of a road
typedef struct {
    int length; // Length of the road
    int num_cars; // Number of cars on the road
} Road;

// Define the structure of a car
typedef struct {
    int speed; // Speed of the car
    int road_index; // Index of the road the car is on
    int position; // Position of the car on the road
} Car;

// Function to initialize the roads
void initialize_roads(Road* roads) {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % MAX_ROAD_LENGTH + 1;
        roads[i].num_cars = 0;
    }
}

// Function to initialize the cars
void initialize_cars(Car* cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % MAX_CAR_SPEED + 1;
        cars[i].road_index = rand() % MAX_ROADS;
        cars[i].position = 0;
    }
}

// Function to move the cars
void move_cars(Road* roads, Car* cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].speed > 0) {
            roads[cars[i].road_index].num_cars++;
            cars[i].position += cars[i].speed;
            if (cars[i].position >= roads[cars[i].road_index].length) {
                cars[i].position = 0;
            }
        }
    }
}

// Function to print the current state of the simulation
void print_state(Road* roads, Car* cars) {
    for (int i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: ", i);
        for (int j = 0; j < roads[i].num_cars; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Initialize the roads and cars
    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];
    initialize_roads(roads);
    initialize_cars(cars);

    // Simulate the traffic flow
    int simulation_time = 0;
    while (simulation_time < 1000) {
        move_cars(roads, cars);
        print_state(roads, cars);
        simulation_time++;
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}