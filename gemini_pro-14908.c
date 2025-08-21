//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_LANES 3
#define NUM_CARS_PER_LANE 10
#define MAX_SPEED 10

struct Car {
    int lane;  // The lane the car is in
    int speed;  // The speed of the car
    int pos;  // The position of the car in the lane
};

struct Lane {
    struct Car cars[NUM_CARS_PER_LANE];  // The cars in the lane
    int num_cars;  // The number of cars in the lane
};

struct TrafficFlowSimulation {
    struct Lane lanes[NUM_LANES];  // The lanes in the simulation
    int time;  // The current time in the simulation
};

void init_simulation(struct TrafficFlowSimulation *sim) {
    for (int i = 0; i < NUM_LANES; i++) {
        sim->lanes[i].num_cars = 0;
    }

    for (int i = 0; i < NUM_CARS_PER_LANE; i++) {
        for (int j = 0; j < NUM_LANES; j++) {
            struct Car *car = &sim->lanes[j].cars[i];
            car->lane = j;
            car->speed = rand() % MAX_SPEED + 1;
            car->pos = rand() % 100;
        }
    }

    sim->time = 0;
}

void update_simulation(struct TrafficFlowSimulation *sim) {
    for (int i = 0; i < NUM_LANES; i++) {
        for (int j = 0; j < sim->lanes[i].num_cars; j++) {
            struct Car *car = &sim->lanes[i].cars[j];

            // Update the car's speed and position
            car->speed += rand() % 3 - 1;
            if (car->speed < 0) {
                car->speed = 0;
            } else if (car->speed > MAX_SPEED) {
                car->speed = MAX_SPEED;
            }

            car->pos += car->speed;

            // Check if the car has reached the end of the lane
            if (car->pos >= 100) {
                // Remove the car from the lane
                sim->lanes[i].num_cars--;
                for (int k = j; k < sim->lanes[i].num_cars; k++) {
                    sim->lanes[i].cars[k] = sim->lanes[i].cars[k + 1];
                }

                // Add the car to the end of the next lane
                struct Lane *next_lane = &sim->lanes[(i + 1) % NUM_LANES];
                next_lane->cars[next_lane->num_cars++] = *car;
            }
        }
    }

    sim->time++;
}

void print_simulation(struct TrafficFlowSimulation *sim) {
    for (int i = 0; i < NUM_LANES; i++) {
        printf("Lane %d:\n", i);
        for (int j = 0; j < sim->lanes[i].num_cars; j++) {
            struct Car *car = &sim->lanes[i].cars[j];
            printf("  Car %d: speed = %d, pos = %d\n", j, car->speed, car->pos);
        }
    }

    printf("Time: %d\n", sim->time);
}

int main() {
    srand(time(NULL));

    struct TrafficFlowSimulation sim;
    init_simulation(&sim);

    for (int i = 0; i < 100; i++) {
        update_simulation(&sim);
        print_simulation(&sim);
    }

    return 0;
}