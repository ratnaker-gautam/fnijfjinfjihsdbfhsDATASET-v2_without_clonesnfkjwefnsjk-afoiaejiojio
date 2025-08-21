//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10

typedef struct {
    int position;  // Position on the road
    int speed;     // Speed of the car
} Car;

// Initialize the road with cars
void init_road(Car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 10 + 1;
    }
}

// Update the position of the cars
void update_cars(Car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;

        // Wrap around to the start of the road if the car reaches the end
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position -= ROAD_LENGTH;
        }
    }
}

// Check for collisions between cars
bool check_collisions(Car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        for (int j = i + 1; j < NUM_CARS; j++) {
            if (cars[i].position == cars[j].position) {
                return true;
            }
        }
    }

    return false;
}

// Print the state of the road
void print_road(Car *cars) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        bool car_present = false;

        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].position == i) {
                printf("C");
                car_present = true;
                break;
            }
        }

        if (!car_present) {
            printf(".");
        }
    }

    printf("\n");
}

int main() {
    Car cars[NUM_CARS];

    init_road(cars);

    while (!check_collisions(cars)) {
        update_cars(cars);
        print_road(cars);
    }

    printf("Collision detected!\n");

    return 0;
}