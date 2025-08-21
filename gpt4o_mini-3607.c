//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define SIMULATION_STEPS 50

typedef struct {
    int position;
    int speed;
} Car;

void initialize_cars(Car cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = i * 3; // Space cars initially
        cars[i].speed = 1 + rand() % 3; // Random speed between 1 and 3
    }
}

void print_road(Car cars[]) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        int car_found = 0;
        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].position == i) {
                printf("C");
                car_found = 1;
                break;
            }
        }
        if (!car_found) {
            printf("-");
        }
    }
    printf("\n");
}

void move_cars(Car cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position + cars[i].speed < ROAD_LENGTH) {
            cars[i].position += cars[i].speed;
        } else {
            cars[i].position = ROAD_LENGTH - 1; // Prevent moving out of bounds
        }
        
        // Simple collision avoidance
        for (int j = 0; j < i; j++) {
            if (cars[i].position >= cars[j].position - 1 && cars[i].position <= cars[j].position + 1) {
                cars[i].position = cars[j].position - 2; // Move behind the car in front
                break;
            }
        }
    }
}

int main() {
    Car cars[NUM_CARS];
    srand(time(0)); // Seed the random number generator

    initialize_cars(cars);

    printf("Traffic Flow Simulation\n");
    printf("=======================\n");
    
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printf("Step %d: ", step);
        print_road(cars);
        move_cars(cars);
        usleep(300000); // Sleep for 300ms to simulate the passing time
    }

    printf("Simulation finished.\n");
    return 0;
}