//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Constants
#define NUM_LANES 3
#define NUM_CARS 10
#define MAX_SPEED 10
#define MIN_SPEED 5
#define ROAD_LENGTH 100

// Structs
typedef struct {
    int lane;
    int position;
    int speed;
} Car;

// Function prototypes
void initialize_cars(Car *cars, int num_cars);
void update_cars(Car *cars, int num_cars);
void display_road(Car *cars, int num_cars);

// Main function
int main() {
    // Initialize the cars
    Car cars[NUM_CARS];
    initialize_cars(cars, NUM_CARS);

    // Update the cars until they reach the end of the road
    while (cars[NUM_CARS - 1].position < ROAD_LENGTH) {
        update_cars(cars, NUM_CARS);
        display_road(cars, NUM_CARS);
    }

    return 0;
}

// Function definitions

// Initialize the cars with random positions and speeds
void initialize_cars(Car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].lane = rand() % NUM_LANES;
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }
}

// Update the cars' positions and speeds
void update_cars(Car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        // Check if the car is in the leftmost lane and is not the first car in its lane
        if (cars[i].lane == 0 && i > 0) {
            // If the car in front is slower, slow down
            if (cars[i - 1].speed < cars[i].speed) {
                cars[i].speed = cars[i - 1].speed;
            }
        }
        // Check if the car is in the rightmost lane and is not the last car in its lane
        else if (cars[i].lane == NUM_LANES - 1 && i < num_cars - 1) {
            // If the car behind is faster, speed up
            if (cars[i + 1].speed > cars[i].speed) {
                cars[i].speed = cars[i + 1].speed;
            }
        }
        // Otherwise, keep the same speed
        else {
            cars[i].speed = cars[i].speed;
        }
        // Update the car's position
        cars[i].position += cars[i].speed;
    }
}

// Display the road with the cars
void display_road(Car *cars, int num_cars) {
    // Clear the screen
    system("clear");

    // Display the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf("-");
    }
    printf("\n");

    // Display the cars
    for (int i = 0; i < num_cars; i++) {
        for (int j = 0; j < cars[i].position; j++) {
            printf(" ");
        }
        printf("C");
    }
    printf("\n");
}