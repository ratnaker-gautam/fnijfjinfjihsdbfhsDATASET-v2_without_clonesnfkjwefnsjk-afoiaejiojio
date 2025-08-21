//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 20
#define ROAD_LENGTH 100
#define SPEED_LIMIT 20

typedef struct {
    int id;
    int speed;
    int position;
    int road_index;
} Car;

typedef struct {
    int length;
    int speed_limit;
    Car* cars[MAX_CARS];
} Road;

void init_road(Road* road, int length, int speed_limit) {
    road->length = length;
    road->speed_limit = speed_limit;
    for (int i = 0; i < MAX_CARS; i++) {
        road->cars[i] = NULL;
    }
}

void init_cars(Car* cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % SPEED_LIMIT + 1;
        cars[i].position = 0;
        cars[i].road_index = -1;
    }
}

void add_car(Road* road, Car* car) {
    for (int i = 0; i < MAX_CARS; i++) {
        if (road->cars[i] == NULL) {
            road->cars[i] = car;
            car->road_index = i;
            return;
        }
    }
}

void move_car(Road* road, Car* car) {
    int distance = car->speed * road->speed_limit / SPEED_LIMIT;
    car->position += distance;
    if (car->position >= road->length) {
        car->position = 0;
    }
}

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    init_road(&roads[0], ROAD_LENGTH, SPEED_LIMIT);
    init_cars(cars, MAX_CARS);

    for (int i = 0; i < MAX_CARS; i++) {
        add_car(&roads[0], &cars[i]);
    }

    while (1) {
        for (int i = 0; i < MAX_ROADS; i++) {
            for (int j = 0; j < MAX_CARS; j++) {
                if (roads[i].cars[j]!= NULL) {
                    move_car(&roads[i], roads[i].cars[j]);
                }
            }
        }
    }

    return 0;
}