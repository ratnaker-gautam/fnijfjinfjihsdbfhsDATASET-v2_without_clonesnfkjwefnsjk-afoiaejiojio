//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 10

struct Road {
    int length;
    int current_cars;
    int max_cars;
};

struct Car {
    int id;
    int current_road;
    int destination_road;
    int wait_time;
};

void init_roads(struct Road roads[MAX_ROADS]) {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].current_cars = 0;
        roads[i].max_cars = roads[i].length;
    }
}

void init_cars(struct Car cars[MAX_CARS], int num_cars) {
    int i;
    for (i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].current_road = rand() % MAX_ROADS;
        cars[i].destination_road = rand() % MAX_ROADS;
        cars[i].wait_time = rand() % MAX_WAIT_TIME;
    }
}

void move_car(struct Road roads[MAX_ROADS], struct Car cars[MAX_CARS], int car_id) {
    int current_road = cars[car_id].current_road;
    int destination_road = cars[car_id].destination_road;
    int wait_time = cars[car_id].wait_time;

    if (current_road == destination_road) {
        // Car has reached its destination
        cars[car_id].current_road = -1;
        roads[current_road].current_cars--;
        roads[destination_road].current_cars++;
        printf("Car %d has reached its destination.\n", car_id);
        return;
    }

    if (wait_time > 0) {
        // Car is waiting
        wait_time--;
        printf("Car %d is waiting...\n", car_id);
        return;
    }

    // Car is moving
    if (roads[current_road].current_cars >= roads[current_road].max_cars) {
        // Current road is full, car cannot move
        printf("Car %d is stuck in traffic on road %d.\n", car_id, current_road);
        return;
    }

    roads[current_road].current_cars--;
    roads[destination_road].current_cars++;
    cars[car_id].current_road = destination_road;
    printf("Car %d has moved from road %d to road %d.\n", car_id, current_road, destination_road);
}

int main() {
    srand(time(NULL));

    struct Road roads[MAX_ROADS];
    init_roads(roads);

    int num_cars = rand() % MAX_CARS + 1;
    struct Car cars[num_cars];
    init_cars(cars, num_cars);

    int i;
    for (i = 0; i < num_cars; i++) {
        int car_id = cars[i].id;
        int current_road = cars[i].current_road;
        int destination_road = cars[i].destination_road;

        while (current_road!= destination_road) {
            move_car(roads, cars, car_id);
        }
    }

    return 0;
}