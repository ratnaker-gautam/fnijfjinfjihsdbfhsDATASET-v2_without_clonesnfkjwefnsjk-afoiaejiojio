//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10
#define EMPTY '.'
#define CAR 'C'

typedef struct {
    int position;
    int speed;
} Car;

void initialize_cars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = 1 + rand() % 3;  // Speed between 1 and 3
    }
}

void print_road(Car cars[], int num_cars) {
    char road[ROAD_LENGTH + 1];
    
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY;
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < num_cars; i++) {
        if (cars[i].position >= 0 && cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = CAR;
        }
    }

    printf("%s\n", road);
}

void update_positions(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].position >= 0 && cars[i].position < ROAD_LENGTH) {
            cars[i].position += cars[i].speed;

            // Reset position if the car goes beyond the end of the road
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position = ROAD_LENGTH - 1; // Stop at the end
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Car cars[NUM_CARS];
    initialize_cars(cars, NUM_CARS);

    for (int steps = 0; steps < 50; steps++) {
        printf("Step %d:\n", steps + 1);
        print_road(cars, NUM_CARS);
        update_positions(cars, NUM_CARS);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}