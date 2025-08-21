//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: shape shifting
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
#define TRAFFIC_LIGHT_DURATION 10

// Create the road
char road[ROAD_LENGTH][ROAD_WIDTH];

// Create the cars
struct car {
    int x;
    int y;
    int speed;
};
struct car cars[MAX_CARS];

// Create the traffic light
int traffic_light_duration = TRAFFIC_LIGHT_DURATION;

// Initialize the road
void init_road() {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        for (int j = 0; j < ROAD_WIDTH; j++) {
            road[i][j] = ' ';
        }
    }
}

// Initialize the cars
void init_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % ROAD_WIDTH;
        cars[i].speed = rand() % 10;
    }
}

// Initialize the traffic light
void init_traffic_light() {
    traffic_light_duration = TRAFFIC_LIGHT_DURATION;
}

// Update the road
void update_road() {
    // Clear the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        for (int j = 0; j < ROAD_WIDTH; j++) {
            road[i][j] = ' ';
        }
    }

    // Draw the cars
    for (int i = 0; i < MAX_CARS; i++) {
        for (int j = 0; j < CAR_LENGTH; j++) {
            for (int k = 0; k < CAR_WIDTH; k++) {
                road[cars[i].x + j][cars[i].y + k] = '#';
            }
        }
    }

    // Draw the traffic light
    if (traffic_light_duration > 0) {
        road[ROAD_LENGTH / 2][ROAD_WIDTH / 2] = 'R';
    } else {
        road[ROAD_LENGTH / 2][ROAD_WIDTH / 2] = 'G';
    }
}

// Update the cars
void update_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        // Update the car's position
        cars[i].x += cars[i].speed;

        // Check if the car has reached the end of the road
        if (cars[i].x >= ROAD_LENGTH) {
            cars[i].x = 0;
        }

        // Check if the car has hit another car
        for (int j = 0; j < MAX_CARS; j++) {
            if (i != j && cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
                // The cars have collided!
                cars[i].speed = 0;
                cars[j].speed = 0;
            }
        }

        // Check if the car has hit the traffic light
        if (cars[i].x == ROAD_LENGTH / 2 && cars[i].y == ROAD_WIDTH / 2) {
            // The car has hit the traffic light!
            if (traffic_light_duration > 0) {
                // The traffic light is red!
                cars[i].speed = 0;
            }
        }
    }
}

// Update the traffic light
void update_traffic_light() {
    if (traffic_light_duration > 0) {
        traffic_light_duration--;
    } else {
        traffic_light_duration = TRAFFIC_LIGHT_DURATION;
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the road
    init_road();

    // Initialize the cars
    init_cars();

    // Initialize the traffic light
    init_traffic_light();

    // Main loop
    while (1) {
        // Update the road
        update_road();

        // Update the cars
        update_cars();

        // Update the traffic light
        update_traffic_light();

        // Print the road
        for (int i = 0; i < ROAD_LENGTH; i++) {
            for (int j = 0; j < ROAD_WIDTH; j++) {
                printf("%c", road[i][j]);
            }
            printf("\n");
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}