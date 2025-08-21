//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: synchronous
/* Traffic Flow Simulation */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 10
#define MAX_SPEED 100

typedef struct {
    int car_count;
    int speed;
    int wait_time;
} Road;

Road roads[MAX_ROADS];
int cars[MAX_CARS];

void init_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].car_count = 0;
        roads[i].speed = rand() % MAX_SPEED + 1;
        roads[i].wait_time = rand() % MAX_WAIT_TIME + 1;
    }
}

void init_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i] = rand() % MAX_ROADS;
    }
}

void move_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        int road = cars[i];
        if (roads[road].car_count < MAX_CARS && roads[road].speed > 0) {
            roads[road].car_count++;
        } else {
            int j;
            for (j = 0; j < MAX_ROADS; j++) {
                if (roads[j].car_count < MAX_CARS && roads[j].speed > 0) {
                    roads[j].car_count++;
                    cars[i] = j;
                    break;
                }
            }
        }
    }
}

void print_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: %d cars, speed %d, wait time %d\n", i, roads[i].car_count, roads[i].speed, roads[i].wait_time);
    }
}

void print_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        printf("Car %d on road %d\n", i, cars[i]);
    }
}

int main() {
    srand(time(NULL));
    init_roads();
    init_cars();

    while (1) {
        move_cars();
        print_roads();
        print_cars();
        sleep(1);
    }

    return 0;
}