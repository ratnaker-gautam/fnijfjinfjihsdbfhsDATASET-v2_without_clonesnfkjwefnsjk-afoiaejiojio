//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road map
#define ROAD_WIDTH 10
#define ROAD_LENGTH 100

// Define the car parameters
#define CAR_LENGTH 3
#define CAR_SPEED_MAX 10

// Define the simulation parameters
#define SIMULATION_TIME 1000

// Define the data structures
typedef struct car {
    int x;
    int y;
    int speed;
} car;

typedef struct road {
    car cars[ROAD_WIDTH][ROAD_LENGTH];
} road;

// Initialize the road
void init_road(road *road) {
    for (int i = 0; i < ROAD_WIDTH; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            road->cars[i][j].x = -1;
            road->cars[i][j].y = -1;
            road->cars[i][j].speed = 0;
        }
    }
}

// Generate a random car
car generate_car() {
    car car;
    car.x = rand() % ROAD_LENGTH;
    car.y = rand() % ROAD_WIDTH;
    car.speed = rand() % CAR_SPEED_MAX + 1;
    return car;
}

// Add a car to the road
void add_car(road *road, car car) {
    for (int i = 0; i < ROAD_WIDTH; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            if (road->cars[i][j].x == -1 && road->cars[i][j].y == -1) {
                road->cars[i][j] = car;
                return;
            }
        }
    }
}

// Move a car
void move_car(road *road, car *car) {
    car->x += car->speed;
    if (car->x >= ROAD_LENGTH) {
        car->x = 0;
    }
}

// Update the road
void update_road(road *road) {
    for (int i = 0; i < ROAD_WIDTH; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            if (road->cars[i][j].x != -1 && road->cars[i][j].y != -1) {
                move_car(road, &road->cars[i][j]);
            }
        }
    }
}

// Draw the road
void draw_road(road *road) {
    for (int i = 0; i < ROAD_WIDTH; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            if (road->cars[i][j].x != -1 && road->cars[i][j].y != -1) {
                printf("C");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the road
    road road;
    init_road(&road);

    // Generate cars
    for (int i = 0; i < 100; i++) {
        car car = generate_car();
        add_car(&road, car);
    }

    // Run the simulation
    for (int t = 0; t < SIMULATION_TIME; t++) {
        // Update the road
        update_road(&road);

        // Draw the road
        draw_road(&road);

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}