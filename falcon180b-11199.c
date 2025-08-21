//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT 10

typedef struct {
    int id;
    int road;
    int position;
    int wait;
} car_t;

car_t cars[MAX_CARS];
int num_cars;
int num_roads;
int road_length[MAX_ROADS];

void init() {
    srand(time(NULL));
    num_cars = rand() % MAX_CARS + 1;
    printf("Number of cars: %d\n", num_cars);

    num_roads = rand() % MAX_ROADS + 1;
    printf("Number of roads: %d\n", num_roads);

    for (int i = 0; i < num_roads; i++) {
        road_length[i] = rand() % 100 + 1;
        printf("Road %d length: %d\n", i, road_length[i]);
    }
}

void create_cars() {
    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].road = rand() % num_roads;
        cars[i].position = 0;
        cars[i].wait = rand() % MAX_WAIT;
    }
}

void move_cars() {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].wait > 0) {
            cars[i].wait--;
        } else {
            cars[i].position++;

            if (cars[i].position == road_length[cars[i].road]) {
                cars[i].position = 0;
            }
        }
    }
}

void print_cars() {
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d on road %d at position %d\n", cars[i].id, cars[i].road, cars[i].position);
    }
}

int main() {
    init();
    create_cars();

    while (1) {
        move_cars();
        print_cars();
        sleep(1);
    }

    return 0;
}