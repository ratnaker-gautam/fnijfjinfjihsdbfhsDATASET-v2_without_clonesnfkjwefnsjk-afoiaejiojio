//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_ROAD_SEGMENTS 10
#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define SPEED_INCREMENT 1
#define ROAD_LENGTH 100

typedef struct {
    int road_id;
    int speed;
    int position;
} Car;

void generate_cars(Car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].road_id = rand() % NUM_ROADS;
        cars[i].speed = MIN_SPEED + rand() % (MAX_SPEED - MIN_SPEED + 1);
        cars[i].position = 0;
    }
}

void move_cars(Car *cars, int *road_lengths) {
    for (int i = 0; i < NUM_CARS; i++) {
        int road_id = cars[i].road_id;
        int speed = cars[i].speed;
        int position = cars[i].position;

        if (position + speed <= road_lengths[road_id]) {
            position += speed;
            cars[i].position = position;
        } else {
            cars[i].position = 0;
        }
    }
}

void print_cars(Car *cars, int *road_lengths) {
    for (int i = 0; i < NUM_CARS; i++) {
        int road_id = cars[i].road_id;
        int speed = cars[i].speed;
        int position = cars[i].position;

        printf("Car %d on road %d with speed %d at position %d\n", i, road_id, speed, position);
    }
}

int main() {
    srand(time(0));

    Car cars[NUM_CARS];
    generate_cars(cars);

    int road_lengths[NUM_ROADS] = {ROAD_LENGTH, ROAD_LENGTH, ROAD_LENGTH, ROAD_LENGTH, ROAD_LENGTH};

    while (1) {
        move_cars(cars, road_lengths);
        print_cars(cars, road_lengths);
    }

    return 0;
}