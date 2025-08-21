//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_ITERATIONS 100
#define DELAY 1000

struct road {
    int length;
    int speed_limit;
    int num_cars;
};

struct car {
    int position;
    int speed;
    int destination;
};

void initialize_roads(struct road roads[]) {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 1000;
        roads[i].speed_limit = rand() % 100;
        roads[i].num_cars = 0;
    }
}

void initialize_cars(struct car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = rand() % MAX_ROADS;
        cars[i].speed = rand() % 100;
        cars[i].destination = rand() % MAX_ROADS;
    }
}

void move_cars(struct road roads[], struct car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        int current_road = cars[i].position;
        int destination_road = cars[i].destination;
        int distance_left = roads[destination_road].length - roads[current_road].length;

        if (distance_left <= cars[i].speed) {
            cars[i].position = destination_road;
        } else {
            roads[current_road].num_cars--;
            roads[destination_road].num_cars++;
            cars[i].position = destination_road;
            cars[i].speed = roads[destination_road].speed_limit;
        }
    }
}

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];
    initialize_roads(roads);

    struct car cars[MAX_CARS];
    int num_cars = rand() % MAX_CARS;
    initialize_cars(cars, num_cars);

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        move_cars(roads, cars, num_cars);
        for (int j = 0; j < MAX_ROADS; j++) {
            printf("%d cars on road %d\n", roads[j].num_cars, j);
        }
        sleep(DELAY);
    }

    return 0;
}