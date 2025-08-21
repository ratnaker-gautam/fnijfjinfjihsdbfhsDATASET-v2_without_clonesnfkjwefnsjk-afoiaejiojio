//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_LANES 3
#define MAX_SPEED 10

// Car struct
typedef struct {
    int id;
    int lane;
    int speed;
    int distance_covered;
} Car;

// List of cars
Car cars[MAX_CARS];

// Simulation parameters
int num_cars = 50;
int num_lanes = 3;
int traffic_density = 50;  // Percentage of cars on the road
int simulation_time = 100;  // Number of time steps

// Initialize the simulation
void init_simulation() {
    // Set the random seed
    srand(time(NULL));

    // Create cars
    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].lane = rand() % num_lanes;
        cars[i].speed = rand() % MAX_SPEED;
        cars[i].distance_covered = 0;
    }
}

// Update the simulation
void update_simulation() {
    // Update the position of each car
    for (int i = 0; i < num_cars; i++) {
        cars[i].distance_covered += cars[i].speed;

        // Check if the car has reached the end of the road
        if (cars[i].distance_covered >= 100) {
            cars[i].distance_covered = 0;
        }

        // Check if the car is too close to the car in front of it
        int car_ahead = i - 1;
        if (cars[i].speed <= MAX_CARS && cars[car_ahead].speed <= MAX_CARS) {
            int distance_to_car_ahead = 100 - cars[i].distance_covered - cars[car_ahead].distance_covered;

            // Decelerate if the car is too close
            if (distance_to_car_ahead < 10) {
                cars[i].speed -= 1;
            }
        }

        // Check if the car is in the wrong lane
        int desired_lane = rand() % num_lanes;
        if (cars[i].lane != desired_lane) {
            // Check if the desired lane is free
            int car_in_desired_lane = i - 1;
            int distance_to_car_in_desired_lane = 100 - cars[i].distance_covered - cars[car_in_desired_lane].distance_covered;

            // Move to the desired lane if it is free
            if (distance_to_car_in_desired_lane >= 10) {
                cars[i].lane = desired_lane;
            }
        }
    }
}

// Print the simulation
void print_simulation() {
    // Print the header
    printf("Time: %d\n", simulation_time);
    printf("---------------------------------------------------------\n");

    // Print the lanes
    for (int i = 0; i < num_lanes; i++) {
        printf("Lane %d: ", i);

        // Print the cars in the lane
        for (int j = 0; j < num_cars; j++) {
            if (cars[j].lane == i) {
                printf("[%d] ", cars[j].id);
            }
        }

        printf("\n");
    }

    // Print the footer
    printf("---------------------------------------------------------\n");
}

// Main function
int main() {
    // Initialize the simulation
    init_simulation();

    // Run the simulation
    for (int i = 0; i < simulation_time; i++) {
        update_simulation();
        print_simulation();
    }

    return 0;
}