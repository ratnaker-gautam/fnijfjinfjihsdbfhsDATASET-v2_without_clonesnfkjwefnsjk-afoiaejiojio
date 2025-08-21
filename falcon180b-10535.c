//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

// Define the number of roads and the number of cars
#define NUM_ROADS 5
#define NUM_CARS 10

// Define the maximum and minimum speed of the cars
#define MAX_SPEED 50
#define MIN_SPEED 10

// Define the time interval for updating the position of the cars
#define TIME_INTERVAL 1

// Define the structure of a car
typedef struct {
    int id;
    int road;
    int speed;
    int position;
} car_t;

// Define the structure of a road
typedef struct {
    int length;
    int num_cars;
    car_t cars[NUM_CARS];
} road_t;

// Initialize the roads
road_t roads[NUM_ROADS] = {{50, 0, {{0, 0, 0, 0}}}, {100, 0, {{0, 0, 0, 0}}}, {150, 0, {{0, 0, 0, 0}}}, {200, 0, {{0, 0, 0, 0}}}, {250, 0, {{0, 0, 0, 0}}}};

// Function to update the position of the cars
void update_cars(road_t* road) {
    int i;
    for(i=0; i<road->num_cars; i++) {
        road->cars[i].position += road->cars[i].speed*TIME_INTERVAL;
        if(road->cars[i].position >= road->length) {
            road->cars[i].position = 0;
        }
    }
}

// Function to print the current state of the roads
void print_roads() {
    int i, j;
    for(i=0; i<NUM_ROADS; i++) {
        printf("Road %d:\n", i+1);
        for(j=0; j<roads[i].num_cars; j++) {
            printf("Car %d: Position %d, Speed %d\n", roads[i].cars[j].id, roads[i].cars[j].position, roads[i].cars[j].speed);
        }
    }
}

// Function to generate the initial state of the roads
void generate_roads() {
    int i, j;
    srand(time(NULL));
    for(i=0; i<NUM_ROADS; i++) {
        roads[i].num_cars = rand()%(NUM_CARS-1)+1;
        for(j=0; j<roads[i].num_cars; j++) {
            roads[i].cars[j].id = rand()%(NUM_CARS-1)+1;
            roads[i].cars[j].road = i;
            roads[i].cars[j].speed = rand()%(MAX_SPEED-MIN_SPEED+1)+MIN_SPEED;
            roads[i].cars[j].position = rand()%roads[i].length;
        }
    }
}

// Main function
int main() {
    generate_roads();
    int i;
    for(i=0; i<100; i++) {
        print_roads();
        update_cars(&roads[i%NUM_ROADS]);
    }
    return 0;
}