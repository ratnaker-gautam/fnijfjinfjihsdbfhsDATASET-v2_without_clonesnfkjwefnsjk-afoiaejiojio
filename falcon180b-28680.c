//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 5
#define MAX_SPEED 50
#define MAX_ROAD_LENGTH 500

typedef struct {
    int num_cars;
    int speed_limit;
    int length;
} Road;

typedef struct {
    int id;
    int current_road;
    int destination_road;
    int wait_time;
} Car;

void init_roads(Road roads[]) {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].num_cars = 0;
        roads[i].speed_limit = rand() % MAX_SPEED + 1;
        roads[i].length = rand() % MAX_ROAD_LENGTH + 1;
    }
}

void init_cars(Car cars[], int num_cars) {
    int i;
    for (i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].current_road = rand() % MAX_ROADS;
        cars[i].destination_road = rand() % MAX_ROADS;
        cars[i].wait_time = rand() % MAX_WAIT_TIME + 1;
    }
}

void move_car(Car* car, Road roads[]) {
    if (car->current_road == car->destination_road) {
        printf("Car %d reached its destination.\n", car->id);
        car->current_road = -1;
        car->destination_road = -1;
    } else if (roads[car->current_road].num_cars < roads[car->current_road].length) {
        roads[car->current_road].num_cars++;
        car->current_road = car->destination_road;
        printf("Car %d moved to road %d.\n", car->id, car->current_road);
    } else {
        car->wait_time--;
        if (car->wait_time == 0) {
            printf("Car %d is waiting at road %d.\n", car->id, car->current_road);
        }
    }
}

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    int num_cars = rand() % MAX_CARS + 1;
    init_roads(roads);
    init_cars(cars, num_cars);

    int i;
    for (i = 0; i < num_cars; i++) {
        move_car(&cars[i], roads);
    }

    return 0;
}