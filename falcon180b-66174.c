//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 5
#define MAX_ROAD_LENGTH 50

typedef struct {
    int length;
    int wait_time;
    int num_cars;
} Road;

typedef struct {
    int id;
    int position;
    int destination;
    int speed;
} Car;

Road roads[MAX_ROADS];
Car cars[MAX_CARS];
int num_roads, num_cars;

void init_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % MAX_ROAD_LENGTH + 1;
        roads[i].wait_time = rand() % MAX_WAIT_TIME + 1;
        roads[i].num_cars = 0;
    }
    num_roads = MAX_ROADS;
}

void init_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].destination = rand() % MAX_ROADS;
        cars[i].speed = rand() % 10 + 1;
    }
    num_cars = MAX_CARS;
}

void move_cars() {
    int i;
    for (i = 0; i < num_cars; i++) {
        if (cars[i].position < roads[cars[i].destination].length) {
            cars[i].position++;
        } else {
            cars[i].position = 0;
        }
    }
}

void print_roads() {
    int i;
    for (i = 0; i < num_roads; i++) {
        printf("Road %d: Length %d, Wait Time %d, Cars %d\n", i, roads[i].length, roads[i].wait_time, roads[i].num_cars);
    }
}

void print_cars() {
    int i;
    for (i = 0; i < num_cars; i++) {
        printf("Car %d: ID %d, Position %d, Destination %d, Speed %d\n", i, cars[i].id, cars[i].position, cars[i].destination, cars[i].speed);
    }
}

int main() {
    srand(time(NULL));
    init_roads();
    init_cars();

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        print_roads();
        print_cars();
        move_cars();
        usleep(100000);
    }

    return 0;
}