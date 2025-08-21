//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the structure for a car
struct Car {
    int id;
    int x_position;
    int y_position;
    int speed;
};

// Define the structure for a street
struct Street {
    int width;
    int length;
};

// Function to initialize the street
void initializeStreet(struct Street* street) {
    srand(time(NULL)); // Set the seed for random number generation
    street->width = rand() % 10 + 1; // Width of the street is between 1 and 10
    street->length = rand() % 10 + 1; // Length of the street is between 1 and 10
}

// Function to initialize the cars
void initializeCars(struct Car* cars, int numCars) {
    srand(time(NULL)); // Set the seed for random number generation
    for (int i = 0; i < numCars; i++) {
        cars[i].id = rand() % 1000 + 1; // Generate a random ID for each car
        cars[i].x_position = rand() % 10 + 1; // Generate a random X position for each car
        cars[i].y_position = rand() % 10 + 1; // Generate a random Y position for each car
        cars[i].speed = rand() % 5 + 1; // Generate a random speed for each car between 1 and 5
    }
}

// Function to simulate the traffic flow
void simulateTrafficFlow(struct Car* cars, struct Street* street, int numCars) {
    int numSteps = 1000; // Number of simulation steps
    int numCarsPerStep = 10; // Number of cars to move per step
    int carIndex;

    // Initialize the street
    initializeStreet(street);

    // Initialize the cars
    initializeCars(cars, numCars);

    // Simulate the traffic flow
    for (int i = 0; i < numSteps; i++) {
        // Move the cars
        for (int j = 0; j < numCarsPerStep; j++) {
            carIndex = rand() % numCars; // Select a random car to move
            if (street->width >= cars[carIndex].x_position + cars[carIndex].speed) {
                cars[carIndex].x_position += cars[carIndex].speed; // Move the car forward
            } else {
                cars[carIndex].x_position = 0; // Reset the car's X position if it goes off the street
            }
            if (street->length >= cars[carIndex].y_position + cars[carIndex].speed) {
                cars[carIndex].y_position += cars[carIndex].speed; // Move the car forward
            } else {
                cars[carIndex].y_position = 0; // Reset the car's Y position if it goes off the street
            }
        }
    }
}

int main() {
    struct Car cars[1000];
    struct Street street;
    int numCars = 1000;

    // Simulate the traffic flow
    simulateTrafficFlow(cars, &street, numCars);

    // Print the results
    printf("Traffic simulation results:\n");
    for (int i = 0; i < numCars; i++) {
        printf("Car %d: X=%d, Y=%d, Speed=%d\n", cars[i].id, cars[i].x_position, cars[i].y_position, cars[i].speed);
    }

    return 0;
}