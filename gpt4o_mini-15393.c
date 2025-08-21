//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10

typedef struct {
    int position;
    int speed; // Speed of the car
} Car;

void initialize_cars(Car* cars) {
    srand(time(0));
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = (rand() % 3) + 1; // Speed between 1 and 3
    }
}

void print_road(Car* cars) {
    char road[ROAD_LENGTH + 1];
    
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0'; // Null-terminate for printing

    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position >= 0 && cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = 'C'; // Represent car with 'C'
        }
    }

    printf("%s\n", road);
}

void move_cars(Car* cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;

        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = -1; // Remove car from road if it goes off
        }
    }
}

int main() {
    Car cars[NUM_CARS];
    int steps = 20;
    
    initialize_cars(cars);
    
    for (int step = 0; step < steps; step++) {
        printf("Step %d:\n", step + 1);
        print_road(cars);
        move_cars(cars);
        usleep(500000); // Sleep for half a second
    }

    printf("Simulation finished!\n");
    return 0;
}