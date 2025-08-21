//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 5
#define MAX_SPEED 50

typedef struct {
    int id;
    int position;
    int speed;
    int wait_time;
} Car;

typedef struct {
    int length;
    int capacity;
    int cars_waiting;
} Road;

Car cars[MAX_CARS];
Road roads[MAX_ROADS];

void init_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].wait_time = rand() % MAX_WAIT_TIME;
    }
}

void init_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].capacity = rand() % 100 + 1;
        roads[i].cars_waiting = 0;
    }
}

void move_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].position < roads[cars[i].position % MAX_ROADS].length) {
            cars[i].position++;
        } else {
            cars[i].position = 0;
        }
    }
}

void print_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        printf("Car %d is at position %d\n", cars[i].id, cars[i].position);
    }
}

void print_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        printf("Road %d has %d cars waiting\n", i, roads[i].cars_waiting);
    }
}

int main() {
    srand(time(NULL));
    init_cars();
    init_roads();

    while (1) {
        move_cars();
        print_cars();
        print_roads();
        sleep(1);
    }

    return 0;
}