//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_CARS 100
#define MAX_SPEED 10

typedef struct car {
    int id;
    int speed;
    int lane;
    int position;
} car_t;

car_t cars[MAX_CARS];
int num_cars = 0;

void init_traffic() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % MAX_SPEED;
        cars[i].lane = rand() % 3;
        cars[i].position = rand() % 1000;
    }
    num_cars = MAX_CARS;
}

void update_traffic() {
    for (int i = 0; i < num_cars; i++) {
        // Update the car's position
        cars[i].position += cars[i].speed;

        // Check if the car has reached the end of the road
        if (cars[i].position >= 1000) {
            // Remove the car from the list of cars
            for (int j = i; j < num_cars - 1; j++) {
                cars[j] = cars[j + 1];
            }
            num_cars--;
        }
    }
}

void display_traffic() {
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d: speed = %d, lane = %d, position = %d\n",
               cars[i].id, cars[i].speed, cars[i].lane, cars[i].position);
    }
}

int main() {
    // Initialize the traffic
    init_traffic();

    // Update the traffic for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        update_traffic();
    }

    // Display the final state of the traffic
    display_traffic();

    return 0;
}