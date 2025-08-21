//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 1000
#define MAX_LANES 10
#define MAX_CARS 1000
#define MAX_TIME 1000

typedef struct {
    int num_lanes;
    int speed_limit;
    int length;
} Road;

typedef struct {
    int road_id;
    int lane;
    int speed;
    int time_left;
} Car;

Road roads[MAX_ROADS];
Car cars[MAX_CARS];

void generate_roads() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].num_lanes = rand() % MAX_LANES + 1;
        roads[i].speed_limit = rand() % 100 + 1;
        roads[i].length = rand() % 1000 + 1;
    }
}

void generate_cars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].road_id = rand() % MAX_ROADS;
        cars[i].lane = rand() % roads[cars[i].road_id].num_lanes;
        cars[i].speed = rand() % roads[cars[i].road_id].speed_limit + 1;
        cars[i].time_left = rand() % MAX_TIME + 1;
    }
}

void print_road(int road_id) {
    printf("Road %d: %d lanes, %d mph speed limit, %d feet long\n", road_id, roads[road_id].num_lanes, roads[road_id].speed_limit, roads[road_id].length);
}

void print_car(int car_id) {
    printf("Car %d on road %d, lane %d, speed %d mph, time left %d seconds\n", car_id, cars[car_id].road_id, cars[car_id].lane, cars[car_id].speed, cars[car_id].time_left);
}

int main() {
    srand(time(NULL));
    generate_roads();
    generate_cars();

    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        print_road(i);
    }

    for (i = 0; i < MAX_CARS; i++) {
        print_car(i);
    }

    return 0;
}