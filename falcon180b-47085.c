//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 2
#define NUM_CARS 100
#define SPEED_LIMIT 50
#define RED_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 20

typedef struct {
    int id;
    int road;
    int lane;
    int speed;
    int dir;
    int wait_time;
} car_t;

void init_cars(car_t cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].road = rand() % NUM_ROADS;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % SPEED_LIMIT + 1;
        cars[i].dir = rand() % 2? 1 : -1;
        cars[i].wait_time = 0;
    }
}

void print_cars(car_t cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        printf("%d: road %d, lane %d, speed %d, dir %d, wait_time %d\n", cars[i].id, cars[i].road, cars[i].lane, cars[i].speed, cars[i].dir, cars[i].wait_time);
    }
}

void update_cars(car_t cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].speed > 0) {
            cars[i].speed--;
        } else if (cars[i].speed < 0) {
            cars[i].speed++;
        }

        if (cars[i].wait_time > 0) {
            cars[i].wait_time--;
        }

        if (cars[i].wait_time == 0 && cars[i].speed == 0) {
            cars[i].speed = rand() % SPEED_LIMIT + 1;
            cars[i].dir = rand() % 2? 1 : -1;
            cars[i].wait_time = rand() % RED_LIGHT_DURATION + GREEN_LIGHT_DURATION;
        }
    }
}

int main() {
    srand(time(NULL));

    car_t cars[NUM_CARS];
    init_cars(cars);

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        print_cars(cars, NUM_CARS);
        update_cars(cars, NUM_CARS);
        sleep(1);
    }

    return 0;
}