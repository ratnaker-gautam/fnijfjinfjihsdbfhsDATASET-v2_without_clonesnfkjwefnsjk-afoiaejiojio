//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LANES 4
#define MAX_CARS 100
#define MAX_TIME 10000

typedef struct car {
    int lane;
    int speed;
    int time_left;
} car_t;

void init_cars(car_t cars[], int num_cars) {
    int i;
    for (i = 0; i < num_cars; i++) {
        cars[i].lane = rand() % MAX_LANES;
        cars[i].speed = rand() % 101;
        cars[i].time_left = rand() % MAX_TIME;
    }
}

void print_cars(car_t cars[], int num_cars) {
    int i;
    for (i = 0; i < num_cars; i++) {
        printf("Car %d: Lane %d, Speed %d, Time left %d\n", i, cars[i].lane, cars[i].speed, cars[i].time_left);
    }
}

void move_cars(car_t cars[], int num_cars) {
    int i;
    for (i = 0; i < num_cars; i++) {
        if (cars[i].time_left > 0) {
            cars[i].time_left--;
        } else {
            printf("Car %d has reached its destination.\n", i);
        }
    }
}

int main() {
    car_t cars[MAX_CARS];
    int num_cars = rand() % MAX_CARS;
    init_cars(cars, num_cars);
    print_cars(cars, num_cars);

    int i;
    for (i = 0; i < MAX_TIME; i++) {
        move_cars(cars, num_cars);
        printf("Time: %d\n", i);
        printf("---------------------------------\n");
        print_cars(cars, num_cars);
    }

    return 0;
}