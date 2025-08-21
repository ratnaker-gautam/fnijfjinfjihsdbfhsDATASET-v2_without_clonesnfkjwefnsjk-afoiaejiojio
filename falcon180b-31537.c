//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define LANE_NUM 3
#define ROW_NUM 5
#define GAP 3
#define GREEN_LIGHT 1
#define RED_LIGHT 0
#define CAR_NUM 20
#define CAR_SPEED 1
#define CAR_SIZE 3

// Function to initialize the lanes and roads
void init() {
    system("clear");
    int i, j;
    for (i = 0; i < ROW_NUM; i++) {
        for (j = 0; j < LANE_NUM; j++) {
            printf("_ ");
        }
        printf("\n");
    }
}

// Function to draw the cars
void draw_car(int lane, int row, int speed) {
    int i;
    for (i = 0; i < speed; i++) {
        printf("* ");
    }
}

// Function to move the cars
void move_car(int car_num, int lane, int speed) {
    int i;
    for (i = 0; i < speed; i++) {
        printf("\b ");
    }
    printf("\b\b");
}

// Function to change the traffic light
void change_light(int light) {
    if (light == GREEN_LIGHT) {
        printf("\a");
        printf("Light changed to red\n");
    }
    else if (light == RED_LIGHT) {
        printf("\a");
        printf("Light changed to green\n");
    }
}

// Function to generate random number of cars
void generate_cars() {
    int i;
    srand(time(NULL));
    for (i = 0; i < CAR_NUM; i++) {
        int lane = rand() % LANE_NUM;
        int row = rand() % ROW_NUM;
        int speed = CAR_SPEED + rand() % 3;
        if (speed > GAP) {
            speed = GAP;
        }
        draw_car(lane, row, speed);
        move_car(i, lane, speed);
    }
}

int main() {
    init();
    generate_cars();
    int light = GREEN_LIGHT;
    while (1) {
        printf("\nPress enter to change the light\n");
        getchar();
        change_light(light);
        light =!light;
        usleep(1000000);
    }
    return 0;
}