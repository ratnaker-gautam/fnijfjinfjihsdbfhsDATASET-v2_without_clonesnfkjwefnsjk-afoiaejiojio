//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LANES 4
#define MAX_CARS 100
#define MAX_SIMULATION_TIME 300

typedef struct {
    int speed;
    int lane;
    int position;
} car_t;

void initialize_cars(car_t cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].speed = rand() % 101;
        cars[i].lane = rand() % MAX_LANES;
        cars[i].position = -cars[i].speed;
    }
}

void print_cars(car_t cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d: Speed %d, Lane %d, Position %d\n", i + 1, cars[i].speed, cars[i].lane, cars[i].position);
    }
}

void update_car_position(car_t *car) {
    car->position += car->speed;
    if (car->position > 1000) {
        car->position = -car->speed;
    }
}

void simulate_traffic(car_t cars[], int num_cars, int simulation_time) {
    srand(time(NULL));
    initialize_cars(cars, num_cars);

    printf("Simulation started...\n");
    for (int i = 0; i < simulation_time; i++) {
        printf("Time: %d\n", i + 1);
        print_cars(cars, num_cars);
        for (int j = 0; j < num_cars; j++) {
            update_car_position(&cars[j]);
        }
    }

    printf("Simulation ended.\n");
}

int main() {
    car_t cars[MAX_CARS];
    int num_cars = rand() % MAX_CARS + 1;
    simulate_traffic(cars, num_cars, MAX_SIMULATION_TIME);
    return 0;
}