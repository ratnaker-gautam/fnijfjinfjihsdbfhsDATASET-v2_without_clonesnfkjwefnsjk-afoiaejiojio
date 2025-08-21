//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random numbers between 0 and 1
double rand_double() {
    return (double)rand() / RAND_MAX;
}

// Function to calculate distance traveled by car in one second
double distance_traveled(double speed) {
    return speed * 0.01; // Convert speed from km/h to m/s
}

// Function to check if car can move in a given direction
int can_move(double speed, double direction) {
    if (direction == 0) {
        // Car can move forwards
        return 1;
    } else if (direction == 1) {
        // Car can move backwards
        return 2;
    } else {
        // Car cannot move in this direction
        return 0;
    }
}

// Function to simulate traffic flow
void traffic_flow(int num_cars, double speed, double direction) {
    srand(time(NULL)); // Seed random number generator with current time

    for (int i = 0; i < num_cars; i++) {
        double distance = 0.0;
        int direction_index = 0; // 0: forward, 1: backward

        while (distance < 1000.0) { // Simulate car moving for 1000 seconds
            // Generate random number between 0 and 1
            double random_number = rand_double();

            // Check if car can move in given direction
            int move_status = can_move(speed, direction_index);

            if (move_status == 1) {
                // Car can move forwards
                if (random_number < 0.5) {
                    // Move car forwards
                    distance += distance_traveled(speed);
                    direction_index = 0;
                } else {
                    // Move car backwards
                    distance -= distance_traveled(speed);
                    direction_index = 1;
                }
            } else if (move_status == 2) {
                // Car can move backwards
                if (random_number < 0.5) {
                    // Move car backwards
                    distance -= distance_traveled(speed);
                    direction_index = 1;
                } else {
                    // Move car forwards
                    distance += distance_traveled(speed);
                    direction_index = 0;
                }
            } else {
                // Car cannot move in this direction
                break;
            }
        }

        // Print car's position and direction
        printf("Car %d: %.2f m, %d\n", i+1, distance, direction_index);
    }
}

int main() {
    int num_cars = 10; // Number of cars in the simulation
    double speed = 30.0; // Speed of cars in km/h
    double direction = 0.0; // Direction of cars (0: forward, 1: backward)

    traffic_flow(num_cars, speed, direction);

    return 0;
}