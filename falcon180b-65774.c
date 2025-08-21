//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 10

typedef struct {
    int road_id;
    int speed;
    int wait_time;
} car_t;

car_t cars[MAX_CARS];

void init_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].road_id = -1;
        cars[i].speed = rand() % 100 + 1;
        cars[i].wait_time = rand() % MAX_WAIT_TIME + 1;
    }
}

void move_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].road_id >= 0) {
            cars[i].road_id += cars[i].speed;
            if (cars[i].road_id >= MAX_ROADS) {
                cars[i].road_id = -1;
            }
        }
    }
}

void display_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].road_id >= 0) {
            printf("Car %d is on road %d\n", i, cars[i].road_id);
        }
    }
}

int main() {
    int i;
    srand(time(NULL));
    init_cars();
    while (1) {
        move_cars();
        display_cars();
        sleep(1);
    }
    return 0;
}