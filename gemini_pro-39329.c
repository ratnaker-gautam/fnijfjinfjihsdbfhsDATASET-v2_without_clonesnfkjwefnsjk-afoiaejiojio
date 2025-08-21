//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
// Romeo and Juliet Traffic Simulation

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Define the number of cars
#define NUM_CARS 10

// Define the directions
#define EAST 0
#define WEST 1
#define NORTH 2
#define SOUTH 3

// Define the maximum speed
#define MAX_SPEED 10

// Define the semaphore
sem_t semaphore;

// Define the car struct
typedef struct car {
    int id;
    int direction;
    int speed;
    int x;
    int y;
} car_t;

// Define the car array
car_t cars[NUM_CARS];

// Define the road array
int road[10][10];

// Initialize the semaphore
void init_semaphore() {
    sem_init(&semaphore, 0, 1);
}

// Initialize the cars
void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].x = rand() % 10;
        cars[i].y = rand() % 10;
    }
}

// Initialize the road
void init_road() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            road[i][j] = 0;
        }
    }
}

// Print the road
void print_road() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", road[i][j]);
        }
        printf("\n");
    }
}

// Move the cars
void move_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Get the car's current position
        int x = cars[i].x;
        int y = cars[i].y;

        // Get the car's direction
        int direction = cars[i].direction;

        // Get the car's speed
        int speed = cars[i].speed;

        // Move the car
        switch (direction) {
            case EAST:
                x += speed;
                break;
            case WEST:
                x -= speed;
                break;
            case NORTH:
                y += speed;
                break;
            case SOUTH:
                y -= speed;
                break;
        }

        // Check if the car has crashed
        if (road[x][y] != 0) {
            printf("Car %d has crashed!\n", cars[i].id);
            exit(1);
        }

        // Update the car's position
        cars[i].x = x;
        cars[i].y = y;

        // Update the road
        road[x][y] = cars[i].id;
    }
}

// Main function
int main() {
    // Initialize the semaphore
    init_semaphore();

    // Initialize the cars
    init_cars();

    // Initialize the road
    init_road();

    // Print the initial road
    print_road();

    // Move the cars
    while (1) {
        move_cars();

        // Print the road
        print_road();
    }

    return 0;
}