//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 2
#define NUM_CARS 10
#define DELAY 100

int road[NUM_ROADS][NUM_LANES];
int car_x[NUM_CARS];
int car_y[NUM_CARS];
int car_speed[NUM_CARS];
int car_direction[NUM_CARS];

void init() {
    for(int i=0; i<NUM_ROADS; i++) {
        for(int j=0; j<NUM_LANES; j++) {
            road[i][j] = 0;
        }
    }
    for(int i=0; i<NUM_CARS; i++) {
        car_x[i] = rand() % NUM_ROADS;
        car_y[i] = rand() % NUM_LANES;
        car_speed[i] = rand() % 5 + 1;
        car_direction[i] = (rand() % 2)? 1 : -1;
    }
}

void draw_road(int road_num, int lane_num) {
    printf(" %d ", road[road_num][lane_num]);
}

void draw_car(int car_num) {
    int x = car_x[car_num];
    int y = car_y[car_num];
    int speed = car_speed[car_num];
    int direction = car_direction[car_num];
    for(int i=0; i<speed; i++) {
        if(direction == 1) {
            printf("\033[A");
        } else {
            printf("\033[B");
        }
        draw_road(x, y);
        usleep(DELAY);
    }
}

void move_car(int car_num) {
    int x = car_x[car_num];
    int y = car_y[car_num];
    int speed = car_speed[car_num];
    int direction = car_direction[car_num];
    if(road[x][y] == 0) {
        road[x][y] = car_num;
        for(int i=0; i<speed; i++) {
            if(direction == 1) {
                printf("\033[A");
            } else {
                printf("\033[B");
            }
            draw_road(x, y);
            usleep(DELAY);
        }
    } else {
        printf("Crash!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    init();
    while(1) {
        for(int i=0; i<NUM_CARS; i++) {
            move_car(i);
        }
        usleep(100000);
    }
    return 0;
}