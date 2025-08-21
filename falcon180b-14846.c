//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 20
#define MAX_LENGTH 1000
#define MAX_SPEED 100
#define MAX_WAIT 5

typedef struct {
    int length;
    int speed;
    int wait;
} Road;

typedef struct {
    int position;
    int speed;
    int wait;
} Car;

Road roads[MAX_ROADS];
Car cars[MAX_CARS];

void init_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % MAX_LENGTH + 1;
        roads[i].speed = rand() % MAX_SPEED + 1;
        roads[i].wait = rand() % MAX_WAIT + 1;
    }
}

void init_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].position = 0;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].wait = rand() % MAX_WAIT + 1;
    }
}

void move_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].position < roads[i % MAX_ROADS].length) {
            cars[i].position++;
        } else {
            cars[i].position = 0;
        }
    }
}

void print_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: Length %d, Speed %d, Wait %d\n", i, roads[i].length, roads[i].speed, roads[i].wait);
    }
}

void print_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        printf("Car %d: Position %d, Speed %d, Wait %d\n", i, cars[i].position, cars[i].speed, cars[i].wait);
    }
}

int main() {
    srand(time(NULL));
    init_roads();
    init_cars();

    int i;
    for (i = 0; i < 100; i++) {
        move_cars();
        printf("Iteration %d:\n", i);
        print_roads();
        print_cars();
        printf("\n");
    }

    return 0;
}