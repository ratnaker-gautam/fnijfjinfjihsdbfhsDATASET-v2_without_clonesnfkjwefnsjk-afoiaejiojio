//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: mind-bending
// Buckle up, my traffic-taming maestro, for a mind-boggling C symphony of moving metal!

#include <stdio.h>
#include <stdlib.h>

#define CAR_COUNT 100 // Let's orchestrate a symphony with a hundred cars
#define ROAD_LENGTH 100 // Our stage is a sprawling 100-unit highway

typedef struct _car {
    int position; // Where's our car on this grand stage?
    int speed; // How fast is it zipping along?
} Car;

// Initialize our fleet of cars, each with a random position and speed
void initializeCars(Car *cars) {
    for (int i = 0; i < CAR_COUNT; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 10 + 1; // Speeds range from 1 to 10 units
    }
}

// Update the positions of all cars for a single time step
void updateCars(Car *cars) {
    for (int i = 0; i < CAR_COUNT; i++) {
        cars[i].position += cars[i].speed; // Advance its position based on its speed
        if (cars[i].position >= ROAD_LENGTH) { // Wrap it around the road if it goes too far
            cars[i].position -= ROAD_LENGTH;
        }
    }
}

// Display the current state of our traffic simulation
void displaySimulation(Car *cars) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        int carCount = 0;
        for (int j = 0; j < CAR_COUNT; j++) { // Count the cars at each position
            if (cars[j].position == i) {
                carCount++;
            }
        }
        printf("%c", carCount > 0 ? '#' : '_'); // Print '#' for cars, '_' for empty road
    }
    printf("\n");
}

int main() {
    Car cars[CAR_COUNT]; // Our fleet of virtual cars
    initializeCars(cars); // Initialize their positions and speeds
    while (1) {
        updateCars(cars); // Advance the cars by one time step
        displaySimulation(cars); // Display the updated traffic state
    }
    return 0;
}