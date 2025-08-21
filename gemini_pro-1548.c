//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100
#define MAX_ACCELERATION 10
#define MIN_DISTANCE 10

typedef struct car {
    double x;
    double v;
    double a;
} car;

void init_cars(car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].x = (double) rand() / (double) RAND_MAX * ROAD_LENGTH;
        cars[i].v = (double) rand() / (double) RAND_MAX * MAX_SPEED;
        cars[i].a = 0;
    }
}

void update_cars(car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        // Update the car's position
        cars[i].x += cars[i].v * 0.1;

        // Update the car's velocity
        double dist_to_front = ROAD_LENGTH;
        for (int j = i + 1; j < num_cars; j++) {
            if (cars[j].x - cars[i].x < dist_to_front) {
                dist_to_front = cars[j].x - cars[i].x;
            }
        }
        double desired_v = fmin(MAX_SPEED, dist_to_front / MIN_DISTANCE * cars[i].v);
        cars[i].v += (desired_v - cars[i].v) * MAX_ACCELERATION * 0.1;

        // Update the car's acceleration
        cars[i].a = (desired_v - cars[i].v) / 0.1;
    }
}

void draw_cars(car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        printf("%c", '#');
    }
    printf("\n");
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the cars
    car cars[NUM_CARS];
    init_cars(cars, NUM_CARS);

    // Update the cars
    for (int i = 0; i < 100; i++) {
        update_cars(cars, NUM_CARS);
        draw_cars(cars, NUM_CARS);
    }

    return 0;
}