//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 10
#define MAX_SPEED 10
#define MIN_SPEED 1
#define WAIT_TIME 100

// Struct to hold road information
typedef struct {
    int length;
    int speed_limit;
    int num_cars;
} Road;

// Struct to hold car information
typedef struct {
    int speed;
    int position;
    int destination;
} Car;

// Function to initialize roads
void init_roads(Road roads[]) {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i].length = rand() % 101;
        roads[i].speed_limit = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        roads[i].num_cars = 0;
    }
}

// Function to initialize cars
void init_cars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].position = 0;
        cars[i].destination = rand() % NUM_ROADS;
    }
}

// Function to move cars along the roads
void move_cars(Car cars[], Road roads[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        int road_index = cars[i].destination;
        if (roads[road_index].num_cars < roads[road_index].length) {
            roads[road_index].num_cars++;
            cars[i].position += cars[i].speed;
            if (cars[i].position >= roads[road_index].length) {
                cars[i].destination = rand() % NUM_ROADS;
                cars[i].position = 0;
            }
        } else {
            int wait_time = rand() % WAIT_TIME;
            printf("Car %d is waiting at road %d for %d seconds.\n", i + 1, road_index + 1, wait_time);
            sleep(wait_time);
        }
    }
}

// Function to print road information
void print_roads(Road roads[], int num_roads) {
    for (int i = 0; i < num_roads; i++) {
        printf("Road %d: Length = %d, Speed Limit = %d, Number of Cars = %d\n", i + 1, roads[i].length, roads[i].speed_limit, roads[i].num_cars);
    }
}

// Function to print car information
void print_cars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d: Speed = %d, Position = %d, Destination = %d\n", i + 1, cars[i].speed, cars[i].position, cars[i].destination);
    }
}

// Main function
int main() {
    srand(time(NULL));

    Road roads[NUM_ROADS];
    init_roads(roads);

    Car cars[NUM_CARS];
    init_cars(cars, NUM_CARS);

    int num_iterations = 100;
    for (int i = 0; i < num_iterations; i++) {
        move_cars(cars, roads, NUM_CARS);
        print_roads(roads, NUM_ROADS);
        print_cars(cars, NUM_CARS);
    }

    return 0;
}