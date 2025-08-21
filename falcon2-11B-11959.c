//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Struct to hold the state of each car
struct Car {
    int id;
    int speed;
    int distance;
    int time;
};

// Function to initialize a car
void init_car(struct Car *car) {
    car->id = rand() % 1000;
    car->speed = rand() % 100 + 1;
    car->distance = 0;
    car->time = 0;
}

// Function to update the state of a car
void update_car(struct Car *car) {
    car->distance += car->speed;
    car->time++;
}

// Function to check if a car has reached its destination
int is_destination_reached(struct Car *car) {
    return car->distance >= car->speed;
}

// Function to print the state of a car
void print_car(struct Car *car) {
    printf("Car %d: Speed %d, Distance %d, Time %d\n", car->id, car->speed, car->distance, car->time);
}

// Main function
int main() {
    // Initialize the cars
    struct Car *cars[1000];
    for (int i = 0; i < 1000; i++) {
        init_car(&cars[i]);
    }

    // Simulate the traffic flow
    srand(time(NULL));
    for (int i = 0; i < 10000; i++) {
        // Pick a random car
        int car_index = rand() % 1000;
        struct Car *car = &cars[car_index];

        // Update the car's state
        update_car(car);

        // Check if the car has reached its destination
        if (is_destination_reached(car)) {
            // Print the car's state
            print_car(car);

            // Reset the car's state
            init_car(car);
        }
    }

    // End of the example
    return 0;
}