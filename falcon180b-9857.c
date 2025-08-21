//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 10
#define ROAD_LENGTH 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define DELAY_TIME 1000

// Define the structure of a car
typedef struct {
    int id;
    int speed;
    int position;
    int direction;
} car_t;

// Define the structure of a road
typedef struct {
    int num_cars;
    car_t cars[NUM_CARS];
} road_t;

// Function to initialize the cars
void init_cars(road_t* road) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        road->cars[i].id = i + 1;
        road->cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        road->cars[i].position = 0;
        road->cars[i].direction = 1;
    }
}

// Function to move the cars
void move_cars(road_t* road) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        if (road->cars[i].direction == 1) {
            road->cars[i].position++;
            if (road->cars[i].position >= ROAD_LENGTH) {
                road->cars[i].direction = 0;
                road->cars[i].position = 0;
            }
        } else {
            road->cars[i].position--;
            if (road->cars[i].position <= 0) {
                road->cars[i].direction = 1;
                road->cars[i].position = ROAD_LENGTH - 1;
            }
        }
    }
}

// Function to print the cars
void print_cars(road_t* road) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("%d: ", road->cars[i].id);
        int j;
        for (j = 0; j < road->cars[i].position; j++) {
            printf("-");
        }
        printf("o");
        for (j = road->cars[i].position; j < ROAD_LENGTH; j++) {
            printf("-");
        }
        printf("\n");
    }
}

// Function to simulate the traffic flow
void simulate_traffic(road_t* road) {
    int i;
    while (1) {
        move_cars(road);
        print_cars(road);
        usleep(DELAY_TIME);
    }
}

int main() {
    srand(time(NULL));
    road_t road;
    init_cars(&road);
    simulate_traffic(&road);
    return 0;
}