//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10

typedef struct car {
    int position;
    int speed;
} car;

void initialize_road(car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 5 + 1;
    }
}

void move_cars(car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].position += cars[i].speed;

        // Wrap around the road if necessary
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position -= ROAD_LENGTH;
        }
    }
}

void check_for_collisions(car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        for (int j = i + 1; j < num_cars; j++) {
            // If two cars are in the same position, they have collided
            if (cars[i].position == cars[j].position) {
                printf("Collision between cars %d and %d at position %d\n", i, j, cars[i].position);
            }
        }
    }
}

void print_road(car *cars, int num_cars) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        int num_cars_at_position = 0;

        for (int j = 0; j < num_cars; j++) {
            if (cars[j].position == i) {
                num_cars_at_position++;
            }
        }

        printf("%d ", num_cars_at_position);
    }

    printf("\n");
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of cars
    car cars[NUM_CARS];

    // Initialize the road
    initialize_road(cars, NUM_CARS);

    // Run the simulation for 100 time steps
    for (int i = 0; i < 100; i++) {
        // Move the cars
        move_cars(cars, NUM_CARS);

        // Check for collisions
        check_for_collisions(cars, NUM_CARS);

        // Print the road
        print_road(cars, NUM_CARS);
    }

    return 0;
}