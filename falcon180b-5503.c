//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define DELAY_TIME 100 // in milliseconds

struct road {
    int length;
    int num_cars;
    int speed_limit;
};

struct car {
    int road_index;
    int position;
    int speed;
};

struct road roads[NUM_ROADS];
struct car cars[NUM_CARS];

void init() {
    srand(time(NULL));

    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i].length = rand() % 10000 + 1;
        roads[i].speed_limit = rand() % 100 + 10;
    }

    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].road_index = rand() % NUM_ROADS;
        cars[i].position = 0;
        cars[i].speed = rand() % 101;
    }
}

void print_road(int road_index) {
    printf("Road %d (length %d, speed limit %d)\n", road_index, roads[road_index].length, roads[road_index].speed_limit);
}

void print_car(int car_index) {
    printf("Car %d on road %d, position %d, speed %d\n", car_index, cars[car_index].road_index, cars[car_index].position, cars[car_index].speed);
}

void move_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        int road_index = cars[i].road_index;
        int speed = cars[i].speed;
        int position = cars[i].position;

        if (position < roads[road_index].length - 1) {
            position += speed;
        } else {
            position = 0;
        }

        cars[i].position = position;
    }
}

int main() {
    init();

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");

        for (int i = 0; i < NUM_ROADS; i++) {
            print_road(i);
        }

        for (int i = 0; i < NUM_CARS; i++) {
            print_car(i);
        }

        move_cars();

        for (int i = 0; i < NUM_ROADS; i++) {
            print_road(i);
        }

        for (int i = 0; i < NUM_CARS; i++) {
            print_car(i);
        }

        usleep(DELAY_TIME * 1000);
    }

    return 0;
}