//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_ROADS 100
#define MAX_CARS 100
#define ROAD_LENGTH 100
#define CAR_LENGTH 10
#define DELAY 100

typedef struct {
    int id;
    int speed;
    int position;
    int direction;
} Car;

typedef struct {
    int id;
    int length;
    int cars[MAX_CARS];
    int count;
} Road;

void init_road(Road *road) {
    road->id = rand() % MAX_ROADS;
    road->length = rand() % ROAD_LENGTH + 1;
    road->count = 0;
}

void init_car(Car *car) {
    car->id = rand() % MAX_CARS;
    car->speed = rand() % 100 + 1;
    car->position = 0;
    car->direction = rand() % 2;
}

void add_car(Road *road, Car *car) {
    if (road->count < MAX_CARS) {
        road->cars[road->count++] = car->id;
    }
}

void move_car(Road *road, Car *car) {
    car->position += car->speed * car->direction;
    if (car->position >= road->length) {
        car->position = 0;
    }
}

int main() {
    srand(time(NULL));
    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    for (int i = 0; i < MAX_ROADS; i++) {
        init_road(&roads[i]);
    }

    for (int i = 0; i < MAX_CARS; i++) {
        init_car(&cars[i]);
        add_car(&roads[rand() % MAX_ROADS], &cars[i]);
    }

    while (1) {
        for (int i = 0; i < MAX_ROADS; i++) {
            for (int j = 0; j < roads[i].count; j++) {
                Car *car = &cars[roads[i].cars[j]];
                move_car(&roads[i], car);
            }
        }
        usleep(DELAY);
    }

    return 0;
}