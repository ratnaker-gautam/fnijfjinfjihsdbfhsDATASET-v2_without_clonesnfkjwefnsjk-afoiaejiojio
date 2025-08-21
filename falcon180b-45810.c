//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 5

typedef struct {
    int road_index;
    int position;
    int wait_time;
} Car;

typedef struct {
    int length;
    int speed_limit;
    int current_speed;
} Road;

void init_road(Road* road, int length, int speed_limit) {
    road->length = length;
    road->speed_limit = speed_limit;
    road->current_speed = speed_limit;
}

void init_cars(Car* cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].road_index = rand() % MAX_ROADS;
        cars[i].position = 0;
        cars[i].wait_time = rand() % MAX_WAIT_TIME;
    }
}

void move_car(Car* car, Road* road) {
    if (car->position < road->length && road->current_speed >= car->wait_time) {
        car->position += road->current_speed;
        road->current_speed = car->wait_time;
    }
}

void update_road_speed(Road* road, int new_speed) {
    road->current_speed = new_speed;
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    Road roads[MAX_ROADS];

    init_cars(cars, MAX_CARS);
    for (int i = 0; i < MAX_ROADS; i++) {
        init_road(&roads[i], rand() % 100 + 1, rand() % 50 + 1);
    }

    while (1) {
        for (int i = 0; i < MAX_ROADS; i++) {
            for (int j = 0; j < MAX_CARS; j++) {
                if (cars[j].road_index == i) {
                    move_car(&cars[j], &roads[i]);
                }
            }
        }

        for (int i = 0; i < MAX_ROADS; i++) {
            if (cars[i].road_index == i) {
                update_road_speed(&roads[i], cars[i].wait_time);
            }
        }
    }

    return 0;
}