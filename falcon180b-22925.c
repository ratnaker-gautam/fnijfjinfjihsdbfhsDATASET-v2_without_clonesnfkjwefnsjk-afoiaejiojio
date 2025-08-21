//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_LANES 10
#define MAX_CARS 1000
#define MAX_WAIT_TIME 10

typedef struct {
    int num_lanes;
    int speed_limit;
} Road;

typedef struct {
    int road_id;
    int lane;
    int speed;
    int wait_time;
} Car;

Road roads[MAX_ROADS];
Car cars[MAX_CARS];

void init_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].num_lanes = rand() % MAX_LANES + 1;
        roads[i].speed_limit = rand() % 101;
    }
}

void init_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].road_id = rand() % MAX_ROADS;
        cars[i].lane = rand() % roads[cars[i].road_id].num_lanes;
        cars[i].speed = rand() % 101;
        cars[i].wait_time = 0;
    }
}

void move_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].wait_time > 0) {
            cars[i].wait_time--;
        } else {
            int new_speed = rand() % 101;
            if (new_speed > roads[cars[i].road_id].speed_limit) {
                new_speed = roads[cars[i].road_id].speed_limit;
            }
            cars[i].speed = new_speed;
        }
    }
}

void print_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        printf("Car %d is on road %d, lane %d, going %d km/h\n", i, cars[i].road_id, cars[i].lane, cars[i].speed);
    }
}

int main() {
    srand(time(NULL));
    init_roads();
    init_cars();

    int num_steps = 100;
    int step;

    for (step = 0; step < num_steps; step++) {
        move_cars();
    }

    print_cars();

    return 0;
}