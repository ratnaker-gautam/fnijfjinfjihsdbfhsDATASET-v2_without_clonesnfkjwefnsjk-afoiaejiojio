//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 100
#define NUM_CARS 500
#define TIME_INTERVAL 1
#define MAX_SPEED 50

struct road {
    int length;
    int speed_limit;
    int num_cars;
};

struct car {
    int id;
    int position;
    int speed;
};

void init_roads(struct road *roads) {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].speed_limit = rand() % 50 + 1;
        roads[i].num_cars = 0;
    }
}

void init_cars(struct car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].speed = MAX_SPEED;
    }
}

void move_cars(struct road *roads, struct car *cars, int time) {
    for (int i = 0; i < NUM_CARS; i++) {
        struct car *car = &cars[i];
        struct road *road = &roads[car->position];

        if (road->num_cars == 0) {
            car->speed = MAX_SPEED;
        } else {
            int distance = road->length / car->speed;
            if (distance > time) {
                car->speed = MAX_SPEED;
            } else {
                car->speed = distance;
            }
        }

        car->position += car->speed;

        if (car->position >= road->length) {
            car->position = 0;
        }
    }
}

int main(void) {
    srand(time(NULL));

    struct road roads[NUM_ROADS];
    init_roads(roads);

    struct car cars[NUM_CARS];
    init_cars(cars);

    while (1) {
        move_cars(roads, cars, TIME_INTERVAL);

        for (int i = 0; i < NUM_ROADS; i++) {
            printf("%d ", roads[i].num_cars);
        }
        printf("\n");

        for (int i = 0; i < NUM_CARS; i++) {
            printf("%d ", cars[i].id);
        }
        printf("\n");

        fflush(stdout);
        sleep(1);
    }

    return 0;
}