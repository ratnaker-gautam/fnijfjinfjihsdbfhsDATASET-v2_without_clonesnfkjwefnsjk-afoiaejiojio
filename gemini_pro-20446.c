//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Paranoid Traffic Flow Simulation

// Constants
#define NUM_LANES 3
#define NUM_CARS 100
#define MAX_SPEED 100
#define MIN_SPEED 50
#define SAFE_DISTANCE 10

// Data structures
typedef struct {
    int id;
    int lane;
    int speed;
    int position;
} Car;

typedef struct {
    Car cars[NUM_CARS];
} TrafficFlow;

// Functions
void initializeTrafficFlow(TrafficFlow *trafficFlow);
void updateTrafficFlow(TrafficFlow *trafficFlow);
void printTrafficFlow(TrafficFlow *trafficFlow);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the traffic flow
    TrafficFlow trafficFlow;
    initializeTrafficFlow(&trafficFlow);

    // Update the traffic flow until the cars reach their destinations
    int i = 0;
    while (i < 1000) {
        updateTrafficFlow(&trafficFlow);
        printTrafficFlow(&trafficFlow);
        i++;
    }

    return 0;
}

// Initialize the traffic flow
void initializeTrafficFlow(TrafficFlow *trafficFlow) {
    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        trafficFlow->cars[i].id = i;
        trafficFlow->cars[i].lane = rand() % NUM_LANES;
        trafficFlow->cars[i].speed = MIN_SPEED + (rand() % (MAX_SPEED - MIN_SPEED));
        trafficFlow->cars[i].position = 0;
    }
}

// Update the traffic flow
void updateTrafficFlow(TrafficFlow *trafficFlow) {
    // Update the positions of the cars
    for (int i = 0; i < NUM_CARS; i++) {
        trafficFlow->cars[i].position += trafficFlow->cars[i].speed;
    }

    // Check for collisions
    for (int i = 0; i < NUM_CARS; i++) {
        for (int j = i + 1; j < NUM_CARS; j++) {
            if (trafficFlow->cars[i].lane == trafficFlow->cars[j].lane &&
                trafficFlow->cars[i].position > trafficFlow->cars[j].position &&
                trafficFlow->cars[i].position - trafficFlow->cars[j].position < SAFE_DISTANCE) {
                // Collision!
                // Slow down the cars
                trafficFlow->cars[i].speed = 0;
                trafficFlow->cars[j].speed = 0;
            }
        }
    }
}

// Print the traffic flow
void printTrafficFlow(TrafficFlow *trafficFlow) {
    // Print the lanes
    for (int i = 0; i < NUM_LANES; i++) {
        printf("Lane %d:", i);
        for (int j = 0; j < NUM_CARS; j++) {
            if (trafficFlow->cars[j].lane == i) {
                printf(" [%d]", trafficFlow->cars[j].id);
            }
        }
        printf("\n");
    }
}