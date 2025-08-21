//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 10

int road_status[MAX_ROADS];
int car_count[MAX_ROADS];
int car_direction[MAX_ROADS];
int car_wait_time[MAX_ROADS];
int car_speed[MAX_ROADS];
int car_location[MAX_ROADS];

int main() {

    int i, j, k, road, car_id, direction, wait_time, speed;

    srand(time(NULL));

    for (i = 0; i < MAX_ROADS; i++) {
        road_status[i] = 0;
        car_count[i] = 0;
        car_direction[i] = 0;
        car_wait_time[i] = 0;
        car_speed[i] = 0;
        car_location[i] = 0;
    }

    for (i = 0; i < MAX_CARS; i++) {
        road = rand() % MAX_ROADS;
        direction = rand() % 2;
        wait_time = rand() % MAX_WAIT_TIME;
        speed = rand() % 10;

        car_id = i + 1;
        printf("Car %d is on road %d, going in direction %d. It will wait for %d seconds and travel at a speed of %d.\n", car_id, road, direction, wait_time, speed);

        car_direction[road] += direction;
        car_wait_time[road] += wait_time;
        car_speed[road] += speed;
        car_count[road]++;
    }

    for (i = 0; i < MAX_ROADS; i++) {
        if (car_count[i] > 0) {
            printf("Road %d has %d cars going in direction %d.\n", i, car_count[i], car_direction[i]);
        }
    }

    return 0;
}