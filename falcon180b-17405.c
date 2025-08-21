//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_WAIT_TIME 5

enum {
    ROAD_EMPTY = 0,
    ROAD_OCCUPIED = 1
};

enum {
    CAR_WAITING = 0,
    CAR_MOVING = 1
};

struct car {
    int id;
    int position;
    int status;
};

struct road {
    int length;
    int status;
};

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];
    struct car cars[MAX_CARS];

    int num_roads = 0;
    int num_cars = 0;

    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].status = ROAD_EMPTY;
        num_roads++;
    }

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].status = CAR_WAITING;
        num_cars++;
    }

    int current_time = 0;

    while (current_time < 600) {
        for (int i = 0; i < num_cars; i++) {
            if (cars[i].status == CAR_WAITING) {
                for (int j = 0; j < num_roads; j++) {
                    if (roads[j].status == ROAD_EMPTY) {
                        cars[i].position = j;
                        roads[j].status = ROAD_OCCUPIED;
                        cars[i].status = CAR_MOVING;
                        break;
                    }
                }
            } else if (cars[i].status == CAR_MOVING) {
                if (roads[cars[i].position].length <= cars[i].position) {
                    cars[i].position = 0;
                    roads[cars[i].position].status = ROAD_EMPTY;
                    cars[i].status = CAR_WAITING;
                } else {
                    cars[i].position++;
                }
            }
        }

        current_time++;
    }

    return 0;
}