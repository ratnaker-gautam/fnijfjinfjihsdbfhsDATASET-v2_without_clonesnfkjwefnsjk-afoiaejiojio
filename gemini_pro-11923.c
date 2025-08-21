//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 3
#define NUM_CARS 50
#define MAX_SPEED 10
#define MIN_SPEED 5

// Represents a car on the road
typedef struct {
    int lane;
    int speed;
} Car;

// Represents the entire road system
typedef struct {
    Car cars[NUM_CARS];
} RoadSystem;

// Initializes the road system with random car positions and speeds
void initializeRoadSystem(RoadSystem *roadSystem) {
    for (int i = 0; i < NUM_CARS; i++) {
        roadSystem->cars[i].lane = rand() % NUM_LANES;
        roadSystem->cars[i].speed = (rand() % (MAX_SPEED - MIN_SPEED + 1)) + MIN_SPEED;
    }
}

// Prints the current state of the road system to the console
void printRoadSystem(RoadSystem *roadSystem) {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: Lane %d, Speed %d\n", i, roadSystem->cars[i].lane, roadSystem->cars[i].speed);
    }
}

// Updates the state of the road system by moving each car forward by its speed
void updateRoadSystem(RoadSystem *roadSystem) {
    for (int i = 0; i < NUM_CARS; i++) {
        roadSystem->cars[i].lane += roadSystem->cars[i].speed;
        
        // Wrap around to the beginning of the road if necessary
        if (roadSystem->cars[i].lane >= NUM_LANES) {
            roadSystem->cars[i].lane -= NUM_LANES;
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));
    
    // Create a road system and initialize it with random car positions and speeds
    RoadSystem roadSystem;
    initializeRoadSystem(&roadSystem);
    
    // Print the initial state of the road system
    printf("Initial state of the road system:\n");
    printRoadSystem(&roadSystem);
    
    // Update the state of the road system 10 times
    for (int i = 0; i < 10; i++) {
        updateRoadSystem(&roadSystem);
    }
    
    // Print the final state of the road system
    printf("Final state of the road system:\n");
    printRoadSystem(&roadSystem);
    
    return 0;
}