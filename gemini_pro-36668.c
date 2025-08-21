//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Road network parameters
#define NUM_ROADS 100
#define ROAD_LENGTH 1000
#define NUM_LANES 2

// Car parameters
#define NUM_CARS 1000
#define CAR_LENGTH 5
#define CAR_MAX_SPEED 100

// Simulation parameters
#define SIMULATION_TIME 600

// Road network
struct road {
    int length;
    int num_lanes;
    int cars[NUM_CARS];
};

// Car
struct car {
    int position;
    int speed;
};

// Initialize the road network
void init_road_network(struct road *roads) {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i].length = ROAD_LENGTH;
        roads[i].num_lanes = NUM_LANES;
        for (int j = 0; j < NUM_CARS; j++) {
            roads[i].cars[j] = -1;
        }
    }
}

// Initialize the cars
void init_cars(struct car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = 0;
        cars[i].speed = 0;
    }
}

// Update the car positions
void update_car_positions(struct road *roads, struct car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        // Get the current road and lane of the car
        int road_index = cars[i].position / ROAD_LENGTH;
        int lane_index = (cars[i].position % ROAD_LENGTH) / (ROAD_LENGTH / NUM_LANES);

        // Check if the car is at the end of the road
        if (cars[i].position >= roads[road_index].length) {
            // Move the car to the next road
            cars[i].position = 0;
            road_index = (road_index + 1) % NUM_ROADS;
            lane_index = 0;
        }

        // Check if the car is in front of another car
        int car_ahead = roads[road_index].cars[lane_index + 1];
        if (car_ahead != -1 && cars[i].position + CAR_LENGTH >= cars[car_ahead].position) {
            // Slow down the car
            cars[i].speed = (cars[car_ahead].speed + cars[i].speed) / 2;
        } else {
            // Accelerate the car
            cars[i].speed += 1;
            if (cars[i].speed > CAR_MAX_SPEED) {
                cars[i].speed = CAR_MAX_SPEED;
            }
        }

        // Update the car's position
        cars[i].position += cars[i].speed;

        // Update the road network
        roads[road_index].cars[lane_index] = i;
        roads[road_index].cars[lane_index + 1] = -1;
    }
}

// Print the traffic flow
void print_traffic_flow(struct road *roads) {
    for (int i = 0; i < NUM_ROADS; i++) {
        for (int j = 0; j < NUM_LANES; j++) {
            for (int k = 0; k < ROAD_LENGTH; k++) {
                int car_index = roads[i].cars[j * (ROAD_LENGTH / NUM_LANES) + k];
                if (car_index != -1) {
                    printf("#");
                } else {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the road network
    struct road roads[NUM_ROADS];
    init_road_network(roads);

    // Initialize the cars
    struct car cars[NUM_CARS];
    init_cars(cars);

    // Run the simulation
    for (int i = 0; i < SIMULATION_TIME; i++) {
        // Update the car positions
        update_car_positions(roads, cars);

        // Print the traffic flow
        print_traffic_flow(roads);
    }

    return 0;
}