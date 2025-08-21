//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 86400 // 24 hours
#define MAX_SPEED 100 // km/h
#define MAX_DISTANCE 1000 // m
#define MIN_DISTANCE 50 // m

typedef struct {
    int road;
    int speed;
    int distance;
} Car;

int roads[MAX_ROADS];
int num_roads;
int num_cars;
Car cars[MAX_CARS];

void init() {
    srand(time(NULL));
    num_roads = rand() % MAX_ROADS + 1;
    num_cars = rand() % MAX_CARS + 1;

    for (int i = 0; i < num_roads; i++) {
        roads[i] = rand() % MAX_ROADS + 1;
    }

    for (int i = 0; i < num_cars; i++) {
        cars[i].road = roads[rand() % num_roads];
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].distance = rand() % MAX_DISTANCE + MIN_DISTANCE;
    }
}

void update_car(int car_id) {
    int road = cars[car_id].road;
    int speed = cars[car_id].speed;
    int distance = cars[car_id].distance;

    if (speed > 0) {
        distance += speed;
        if (distance > MAX_DISTANCE) {
            distance = MAX_DISTANCE;
        }
    } else {
        distance -= speed;
        if (distance < MIN_DISTANCE) {
            distance = MIN_DISTANCE;
        }
    }

    cars[car_id].distance = distance;
}

void simulate(int time) {
    for (int i = 0; i < num_cars; i++) {
        for (int j = 0; j < time; j++) {
            update_car(i);
        }
    }
}

int main() {
    init();
    int time = rand() % MAX_TIME + 1;
    simulate(time);

    for (int i = 0; i < num_cars; i++) {
        printf("Car %d on road %d traveled %d meters in %d seconds.\n", i + 1, cars[i].road, cars[i].distance, time);
    }

    return 0;
}