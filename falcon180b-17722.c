//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROADS 10
#define MAX_CARS 50
#define MAX_STEPS 100

struct Road {
    int length;
    int speed_limit;
    int num_cars;
};

struct Car {
    int speed;
    int position;
    int road_index;
};

void init_roads(struct Road* roads) {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].speed_limit = rand() % 50 + 1;
        roads[i].num_cars = 0;
    }
}

void init_cars(struct Car* cars) {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % 50 + 1;
        cars[i].position = 0;
        cars[i].road_index = -1;
    }
}

void add_car(struct Road* roads, struct Car* cars) {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        if (roads[i].num_cars < roads[i].length) {
            int j;
            for (j = 0; j < MAX_CARS; j++) {
                if (cars[j].road_index == -1) {
                    cars[j].road_index = i;
                    roads[i].num_cars++;
                    break;
                }
            }
        }
    }
}

void move_cars(struct Road* roads, struct Car* cars) {
    int i, j;
    for (i = 0; i < MAX_ROADS; i++) {
        for (j = 0; j < roads[i].num_cars; j++) {
            int car_index = -1;
            int speed = roads[i].speed_limit;
            if (speed > cars[j].speed) {
                speed = cars[j].speed;
            }
            if (cars[j].position + speed > roads[i].length) {
                cars[j].position = roads[i].length;
            } else {
                cars[j].position += speed;
            }
        }
    }
}

int main() {
    struct Road roads[MAX_ROADS];
    struct Car cars[MAX_CARS];

    init_roads(roads);
    init_cars(cars);

    int steps = 0;
    while (steps < MAX_STEPS) {
        add_car(roads, cars);
        move_cars(roads, cars);
        steps++;
    }

    return 0;
}