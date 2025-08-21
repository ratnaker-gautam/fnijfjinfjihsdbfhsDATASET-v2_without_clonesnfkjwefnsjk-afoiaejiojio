//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road and traffic light states
#define ROAD_LENGTH 100
#define NUM_TRAFFIC_LIGHTS 3
#define TRAFFIC_LIGHT_STATES 3
#define STATE_RED 0
#define STATE_YELLOW 1
#define STATE_GREEN 2

// Define the car states
#define CAR_STATE_STOPPED 0
#define CAR_STATE_MOVING 1

// Define the maximum speed of the cars
#define MAX_SPEED 10

// Create a struct to represent a car
typedef struct {
    int x; // The position of the car on the road
    int speed; // The speed of the car
    int state; // The state of the car
} Car;

// Create a struct to represent a traffic light
typedef struct {
    int state; // The state of the traffic light
    int time_remaining; // The time remaining in the current state
} TrafficLight;

// Create an array of cars
Car cars[10];

// Create an array of traffic lights
TrafficLight traffic_lights[NUM_TRAFFIC_LIGHTS];

// Initialize the simulation
void init_simulation() {
    // Initialize the cars
    for (int i = 0; i < 10; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED;
        cars[i].state = CAR_STATE_STOPPED;
    }

    // Initialize the traffic lights
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
        traffic_lights[i].state = STATE_RED;
        traffic_lights[i].time_remaining = rand() % 10;
    }
}

// Update the simulation
void update_simulation() {
    // Update the cars
    for (int i = 0; i < 10; i++) {
        // If the car is stopped, check if it can start moving
        if (cars[i].state == CAR_STATE_STOPPED) {
            // Get the traffic light in front of the car
            TrafficLight *traffic_light = &traffic_lights[cars[i].x / ROAD_LENGTH];

            // If the traffic light is green, the car can start moving
            if (traffic_light->state == STATE_GREEN) {
                cars[i].state = CAR_STATE_MOVING;
            }
        }

        // If the car is moving, update its position
        if (cars[i].state == CAR_STATE_MOVING) {
            cars[i].x += cars[i].speed;

            // If the car has reached the end of the road, wrap it around to the beginning
            if (cars[i].x >= ROAD_LENGTH) {
                cars[i].x -= ROAD_LENGTH;
            }
        }
    }

    // Update the traffic lights
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
        // Decrement the time remaining in the current state
        traffic_lights[i].time_remaining--;

        // If the time remaining in the current state is 0, change to the next state
        if (traffic_lights[i].time_remaining == 0) {
            traffic_lights[i].state = (traffic_lights[i].state + 1) % TRAFFIC_LIGHT_STATES;
            traffic_lights[i].time_remaining = rand() % 10;
        }
    }
}

// Draw the simulation
void draw_simulation() {
    // Clear the screen
    system("clear");

    // Draw the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf("-");
    }
    printf("\n");

    // Draw the traffic lights
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
        switch (traffic_lights[i].state) {
            case STATE_RED:
                printf("R");
                break;
            case STATE_YELLOW:
                printf("Y");
                break;
            case STATE_GREEN:
                printf("G");
                break;
        }
    }
    printf("\n");

    // Draw the cars
    for (int i = 0; i < 10; i++) {
        if (cars[i].state == CAR_STATE_STOPPED) {
            printf("S");
        } else {
            printf("M");
        }
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the simulation
    init_simulation();

    // Run the simulation
    while (1) {
        // Update the simulation
        update_simulation();

        // Draw the simulation
        draw_simulation();

        // Sleep for a short period of time
        usleep(100000);
    }

    return 0;
}