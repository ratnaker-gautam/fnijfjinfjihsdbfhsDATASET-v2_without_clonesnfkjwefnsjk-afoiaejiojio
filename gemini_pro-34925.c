//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ROAD_LENGTH 1000  // in meters
#define NUM_CARS 100      // number of cars
#define MAX_SPEED 10      // in meters per second
#define MIN_SPEED 5       // in meters per second
#define TIME_STEP 1        // in seconds

// Define the car struct
typedef struct {
    int id;
    double position;
    double speed;
} Car;

// Generate a random number between min and max
double rand_range(double min, double max) {
    return min + ((double)rand() / RAND_MAX) * (max - min);
}

// Initialize the cars
void init_cars(Car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].position = rand_range(0, ROAD_LENGTH);
        cars[i].speed = rand_range(MIN_SPEED, MAX_SPEED);
    }
}

// Update the cars' positions and speeds
void update_cars(Car *cars, int num_cars, double time_step) {
    for (int i = 0; i < num_cars; i++) {
        // Update the car's position
        cars[i].position += cars[i].speed * time_step;

        // Wrap the car's position around if it goes off the road
        if (cars[i].position > ROAD_LENGTH) {
            cars[i].position -= ROAD_LENGTH;
        } else if (cars[i].position < 0) {
            cars[i].position += ROAD_LENGTH;
        }

        // Update the car's speed
        //cars[i].speed += rand_range(-1, 1);
        if((int)cars[i].position%100==0) cars[i].speed+=rand_range(-1.,1.);

        // Clamp the car's speed to the minimum and maximum speeds
        if (cars[i].speed < MIN_SPEED) {
            cars[i].speed = MIN_SPEED;
        } else if (cars[i].speed > MAX_SPEED) {
            cars[i].speed = MAX_SPEED;
        }
    }
}

// Check for collisions
int check_collisions(Car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        for (int j = i + 1; j < num_cars; j++) {
            // Check if the cars are too close together
            if (fabs(cars[i].position - cars[j].position) < 5) {
                return 1;
            }
        }
    }

    return 0;
}

// Print the cars' positions
void print_cars(Car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d: position = %f, speed = %f\n", cars[i].id, cars[i].position, cars[i].speed);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the cars
    Car cars[NUM_CARS];

    // Initialize the cars
    init_cars(cars, NUM_CARS);

    // Run the simulation
    for (int t = 0; t < 1000; t++) {
        // Update the cars' positions and speeds
        update_cars(cars, NUM_CARS, TIME_STEP);

        // Check for collisions
        if (check_collisions(cars, NUM_CARS)) {
            printf("Collision at time %d!\n", t);
            break;
        }

        // Print the cars' positions
        print_cars(cars, NUM_CARS);
    }

    return 0;
}