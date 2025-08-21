//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 3
#define NUM_CARS 50
#define MAX_SPEED 5
#define MIN_SPEED 1
#define MIN_DISTANCE 5
#define MAX_DISTANCE 10
#define DELAY 100

int road[NUM_ROADS][NUM_LANES];
int car_count[NUM_ROADS];
int car_speed[NUM_ROADS];
int car_distance[NUM_ROADS];
int car_lane[NUM_ROADS];
int car_index[NUM_ROADS];

void init_road() {
    for (int i = 0; i < NUM_ROADS; ++i) {
        for (int j = 0; j < NUM_LANES; ++j) {
            road[i][j] = 0;
        }
    }
}

void init_car(int road_index, int speed, int distance, int lane) {
    car_count[road_index]++;
    car_speed[road_index] += speed;
    car_distance[road_index] += distance;
    car_lane[road_index] += lane;
    car_index[road_index] = (int) rand() % NUM_LANES;
    road[road_index][car_index[road_index]] += speed;
}

void simulate_road(int road_index, int time) {
    for (int i = 0; i < NUM_LANES; ++i) {
        if (road[road_index][i] > 0) {
            road[road_index][i] -= car_speed[road_index] / car_count[road_index];
        } else {
            road[road_index][i] = 0;
        }
    }
    for (int i = 0; i < car_count[road_index]; ++i) {
        road[road_index][car_index[road_index]] += car_speed[road_index] / car_count[road_index];
        car_index[road_index] = (car_index[road_index] + 1) % NUM_LANES;
    }
}

void print_road(int road_index) {
    for (int i = 0; i < NUM_LANES; ++i) {
        for (int j = 0; j < road[road_index][i]; ++j) {
            printf("*");
        }
        printf(" ");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init_road();
    for (int i = 0; i < NUM_ROADS; ++i) {
        init_car(i, rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED, rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE, rand() % NUM_LANES);
    }
    printf("Initial state:\n");
    for (int i = 0; i < NUM_ROADS; ++i) {
        print_road(i);
    }
    while (1) {
        for (int i = 0; i < NUM_ROADS; ++i) {
            simulate_road(i, DELAY);
        }
        printf("\n");
        for (int i = 0; i < NUM_ROADS; ++i) {
            print_road(i);
        }
    }
    return 0;
}