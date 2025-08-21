//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road
#define ROAD_LENGTH 100
#define ROAD_WIDTH 10

// Define the cars
#define MAX_CARS 100
#define CAR_LENGTH 5
#define CAR_WIDTH 2

// Define the traffic light
#define GREEN 0
#define YELLOW 1
#define RED 2

// Define the simulation parameters
#define SIMULATION_TIME 1000

// Create the road
int road[ROAD_LENGTH][ROAD_WIDTH];

// Create the cars
struct car {
    int x;
    int y;
    int speed;
};

struct car cars[MAX_CARS];

// Create the traffic light
int traffic_light = GREEN;

// Initialize the simulation
void init_simulation() {
    // Initialize the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        for (int j = 0; j < ROAD_WIDTH; j++) {
            road[i][j] = 0;
        }
    }

    // Initialize the cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % ROAD_WIDTH;
        cars[i].speed = rand() % 10;
    }

    // Initialize the traffic light
    traffic_light = GREEN;
}

// Update the simulation
void update_simulation() {
    // Update the cars
    for (int i = 0; i < MAX_CARS; i++) {
        // Check if the car is at the end of the road
        if (cars[i].x + CAR_LENGTH >= ROAD_LENGTH) {
            cars[i].x = 0;
        }

        // Check if the car is stopped by the traffic light
        if (traffic_light == RED && cars[i].x < 50) {
            cars[i].speed = 0;
        }

        // Update the car's position
        cars[i].x += cars[i].speed;

        // Check if the car has crashed into another car
        for (int j = 0; j < MAX_CARS; j++) {
            if (i == j) {
                continue;
            }

            if (cars[i].x + CAR_LENGTH > cars[j].x && cars[i].x < cars[j].x + CAR_LENGTH && cars[i].y == cars[j].y) {
                cars[i].speed = 0;
                cars[j].speed = 0;
            }
        }
    }

    // Update the traffic light
    if (traffic_light == GREEN) {
        if (rand() % 100 < 10) {
            traffic_light = YELLOW;
        }
    } else if (traffic_light == YELLOW) {
        if (rand() % 100 < 50) {
            traffic_light = RED;
        }
    } else if (traffic_light == RED) {
        if (rand() % 100 < 10) {
            traffic_light = GREEN;
        }
    }
}

// Draw the simulation
void draw_simulation() {
    // Clear the console
    system("cls");

    // Draw the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        for (int j = 0; j < ROAD_WIDTH; j++) {
            if (road[i][j] == 0) {
                printf(" ");
            } else if (road[i][j] == 1) {
                printf("#");
            }
        }
        printf("\n");
    }

    // Draw the cars
    for (int i = 0; i < MAX_CARS; i++) {
        for (int j = cars[i].x; j < cars[i].x + CAR_LENGTH; j++) {
            road[j][cars[i].y] = 1;
        }
    }

    // Draw the traffic light
    if (traffic_light == GREEN) {
        printf("GREEN\n");
    } else if (traffic_light == YELLOW) {
        printf("YELLOW\n");
    } else if (traffic_light == RED) {
        printf("RED\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the simulation
    init_simulation();

    // Run the simulation
    for (int i = 0; i < SIMULATION_TIME; i++) {
        // Update the simulation
        update_simulation();

        // Draw the simulation
        draw_simulation();
    }

    return 0;
}