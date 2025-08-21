//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 100

int road_length[MAX_ROADS];
int road_capacity[MAX_ROADS];
int car_count[MAX_ROADS];
int car_speed[MAX_ROADS];
int car_time[MAX_ROADS];

void init_road(int r) {
    road_length[r] = rand() % 100 + 1;
    road_capacity[r] = road_length[r] * 3;
    car_count[r] = 0;
}

void add_car(int r, int speed) {
    if (car_count[r] < road_capacity[r]) {
        car_count[r]++;
        car_speed[r] += speed;
        car_time[r] = 0;
    }
}

void move_cars(int r) {
    int i;
    for (i = 0; i < car_count[r]; i++) {
        car_time[r]++;
        if (car_time[r] >= road_length[r]) {
            car_time[r] = 0;
            car_count[r]--;
        }
    }
}

int main() {
    int i, r, c, speed;
    srand(time(NULL));
    for (r = 0; r < MAX_ROADS; r++) {
        init_road(r);
    }
    for (c = 0; c < MAX_CARS; c++) {
        r = rand() % MAX_ROADS;
        speed = rand() % 11 + 1;
        add_car(r, speed);
    }
    for (i = 0; i < MAX_TIME; i++) {
        for (r = 0; r < MAX_ROADS; r++) {
            move_cars(r);
        }
        printf("\rTraffic Flow Simulation - Time: %d", i);
        fflush(stdout);
    }
    return 0;
}