//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define NUM_SECONDS 1000

int roads[NUM_ROADS];
int cars[NUM_ROADS];
int road_length[NUM_ROADS];
int car_speed[NUM_ROADS];
int car_length[NUM_ROADS];
int car_position[NUM_ROADS];
int car_direction[NUM_ROADS];
int car_timer[NUM_ROADS];
int car_count[NUM_ROADS];
int car_index[NUM_ROADS];

void init_road(int road_num) {
    roads[road_num] = 0;
    cars[road_num] = 0;
    road_length[road_num] = rand() % 100 + 1;
    car_speed[road_num] = rand() % 10 + 1;
    car_length[road_num] = rand() % 10 + 1;
    car_position[road_num] = 0;
    car_direction[road_num] = 1;
    car_timer[road_num] = 0;
    car_count[road_num] = 0;
    car_index[road_num] = 0;
}

void init_cars(int road_num) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[road_num]++;
        car_position[road_num] += car_length[road_num];
        car_timer[road_num] = rand() % 100 + 1;
        car_count[road_num]++;
    }
}

void move_cars(int road_num) {
    int i;
    for (i = 0; i < cars[road_num]; i++) {
        if (car_timer[road_num] == 0) {
            car_position[road_num] -= car_speed[road_num];
            car_timer[road_num] = rand() % 100 + 1;
        } else {
            car_timer[road_num]--;
        }
        if (car_position[road_num] < 0) {
            car_position[road_num] = road_length[road_num] - car_length[road_num];
            car_direction[road_num] = -1;
        } else if (car_position[road_num] >= road_length[road_num]) {
            car_position[road_num] = 0;
            car_direction[road_num] = 1;
        }
    }
}

void draw_road(int road_num) {
    int i;
    for (i = 0; i < cars[road_num]; i++) {
        printf(".");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < NUM_ROADS; i++) {
        init_road(i);
        init_cars(i);
    }
    int road_index = 0;
    while (road_index < NUM_ROADS) {
        move_cars(road_index);
        draw_road(road_index);
        road_index++;
    }
    return 0;
}