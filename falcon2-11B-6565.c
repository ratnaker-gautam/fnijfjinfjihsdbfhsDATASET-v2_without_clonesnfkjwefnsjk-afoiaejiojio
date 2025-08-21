//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_TRAFFIC 100

struct road {
    int id;
    int num_lanes;
    int num_cars;
};

struct car {
    int id;
    struct road* road;
    int lane;
    int speed;
};

struct road roads[MAX_ROADS];
struct car cars[MAX_TRAFFIC];

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].num_lanes = rand() % 10 + 1;
        roads[i].num_cars = 0;
    }

    for (int i = 0; i < MAX_TRAFFIC; i++) {
        cars[i].id = i;
        cars[i].road = NULL;
        cars[i].lane = -1;
        cars[i].speed = 0;
    }

    int num_cars_per_road = 0;
    for (int i = 0; i < MAX_ROADS; i++) {
        int num_cars_on_road = rand() % MAX_TRAFFIC;
        if (num_cars_per_road + num_cars_on_road <= MAX_TRAFFIC) {
            num_cars_per_road += num_cars_on_road;
            for (int j = 0; j < num_cars_on_road; j++) {
                cars[j].road = &roads[i];
                cars[j].lane = rand() % roads[i].num_lanes;
            }
        }
    }

    int num_cars_per_lane = 0;
    for (int i = 0; i < MAX_ROADS; i++) {
        for (int j = 0; j < roads[i].num_lanes; j++) {
            for (int k = 0; k < num_cars_per_road; k++) {
                cars[k].lane = j;
            }
        }
    }

    int num_cars_per_speed = 0;
    for (int i = 0; i < MAX_ROADS; i++) {
        for (int j = 0; j < roads[i].num_lanes; j++) {
            for (int k = 0; k < num_cars_per_lane; k++) {
                cars[k].speed = rand() % 10 + 1;
            }
        }
    }

    for (int i = 0; i < MAX_ROADS; i++) {
        for (int j = 0; j < roads[i].num_lanes; j++) {
            for (int k = 0; k < num_cars_per_lane; k++) {
                printf("Car %d on road %d lane %d with speed %d\n", cars[k].id, roads[i].id, j, cars[k].speed);
            }
        }
    }

    return 0;
}