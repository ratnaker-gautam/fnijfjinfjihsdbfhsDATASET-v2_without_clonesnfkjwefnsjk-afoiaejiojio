//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_TIME 300
#define SPEED_LIMIT 30

// Struct for road
typedef struct {
    int length;
    int speed_limit;
    int num_cars;
} Road;

// Struct for car
typedef struct {
    int position;
    int speed;
} Car;

// Function to initialize a road
void init_road(Road *road, int length, int speed_limit) {
    road->length = length;
    road->speed_limit = speed_limit;
    road->num_cars = 0;
}

// Function to initialize a car
void init_car(Car *car, int position, int speed) {
    car->position = position;
    car->speed = speed;
}

// Function to add a car to a road
void add_car(Road *road, Car *car) {
    road->num_cars++;
}

// Function to remove a car from a road
void remove_car(Road *road, Car *car) {
    road->num_cars--;
}

// Function to update car positions and speeds
void update_cars(Road *road, Car *cars, int num_cars, int time_step) {
    for (int i = 0; i < num_cars; i++) {
        int new_position = cars[i].position + cars[i].speed * time_step;
        if (new_position > road->length) {
            remove_car(road, &cars[i]);
        } else {
            cars[i].position = new_position;
        }
    }
}

// Function to check if a car is speeding
int is_speeding(Road *road, Car *car) {
    return car->speed > road->speed_limit;
}

// Function to print road information
void print_road(Road *road) {
    printf("Road length: %d\n", road->length);
    printf("Speed limit: %d\n", road->speed_limit);
    printf("Number of cars: %d\n", road->num_cars);
}

// Function to print car information
void print_car(Car *car) {
    printf("Position: %d\n", car->position);
    printf("Speed: %d\n", car->speed);
}

int main() {
    srand(time(NULL));

    // Initialize roads
    Road roads[MAX_ROADS];
    for (int i = 0; i < MAX_ROADS; i++) {
        int length = rand() % 100 + 1;
        int speed_limit = SPEED_LIMIT;
        init_road(&roads[i], length, speed_limit);
    }

    // Initialize cars
    Car cars[MAX_CARS];
    int num_cars = 0;
    for (int i = 0; i < MAX_CARS && num_cars < MAX_CARS; i++) {
        int position = 0;
        int speed = rand() % (SPEED_LIMIT - 1) + 1;
        init_car(&cars[i], position, speed);
        add_car(&roads[rand() % MAX_ROADS], &cars[i]);
        num_cars++;
    }

    // Simulate traffic flow
    int time = 0;
    while (time < MAX_TIME) {
        printf("Time: %d\n", time);
        for (int i = 0; i < MAX_ROADS; i++) {
            print_road(&roads[i]);
        }
        time++;
        update_cars(&roads[rand() % MAX_ROADS], cars, num_cars, 1);
    }

    return 0;
}