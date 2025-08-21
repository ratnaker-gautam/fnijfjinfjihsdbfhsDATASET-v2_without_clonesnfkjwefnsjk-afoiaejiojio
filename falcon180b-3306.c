//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 5

struct road {
    int length;
    int capacity;
    int num_cars;
};

struct car {
    int speed;
    int road_index;
    int wait_time;
};

void init_roads(struct road *roads) {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 101;
        roads[i].capacity = roads[i].length * 2;
        roads[i].num_cars = 0;
    }
}

void init_cars(struct car *cars, int num_cars) {
    int i;
    for (i = 0; i < num_cars; i++) {
        cars[i].speed = rand() % 51 + 50;
        cars[i].road_index = rand() % MAX_ROADS;
        cars[i].wait_time = 0;
    }
}

void simulate_traffic(struct road *roads, struct car *cars, int num_cars) {
    int i, j, k;
    for (i = 0; i < num_cars; i++) {
        if (cars[i].wait_time > 0) {
            cars[i].wait_time--;
        } else {
            if (roads[cars[i].road_index].num_cars < roads[cars[i].road_index].capacity) {
                roads[cars[i].road_index].num_cars++;
                cars[i].road_index = (cars[i].road_index + 1) % MAX_ROADS;
            } else {
                cars[i].wait_time = rand() % MAX_WAIT_TIME + 1;
            }
        }
        if (cars[i].road_index == 0) {
            printf("Car %d has reached the end of the road.\n", i + 1);
        }
    }
}

int main() {
    srand(time(NULL));
    struct road roads[MAX_ROADS];
    init_roads(roads);
    int num_cars = rand() % MAX_CARS + 1;
    struct car cars[num_cars];
    init_cars(cars, num_cars);
    int max_iterations = num_cars * roads[0].length;
    int iterations = 0;
    while (iterations < max_iterations) {
        simulate_traffic(roads, cars, num_cars);
        iterations++;
    }
    return 0;
}