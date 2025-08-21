//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 100
#define MAX_ROADS 10
#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2

int roads[MAX_ROADS];
int cars[MAX_CARS];
int num_roads;
int num_cars;

void init() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i] = GREEN_LIGHT;
    }
    for (i = 0; i < MAX_CARS; i++) {
        cars[i] = 0;
    }
    num_roads = 0;
    num_cars = 0;
}

void add_road() {
    num_roads++;
    roads[num_roads - 1] = GREEN_LIGHT;
}

void add_car(int road, int speed) {
    num_cars++;
    cars[num_cars - 1] = road;
    int car_speed = speed;
    while (car_speed > 0) {
        if (roads[road] == GREEN_LIGHT) {
            road++;
            car_speed--;
        } else {
            break;
        }
    }
    cars[num_cars - 1] = road;
}

void change_light(int road, int light) {
    roads[road] = light;
}

int main() {
    init();
    add_road();
    add_road();
    add_car(0, 5);
    add_car(1, 2);
    int i;
    for (i = 0; i < 100; i++) {
        int road = (i % num_roads) + 1;
        int car = (i % num_cars) + 1;
        if (roads[road] == GREEN_LIGHT) {
            if (car == 1) {
                printf("Car 1 is moving on road %d\n", road);
            } else if (car == 2) {
                printf("Car 2 is moving on road %d\n", road);
            }
        } else if (roads[road] == YELLOW_LIGHT) {
            if (car == 1) {
                printf("Car 1 is slowing down on road %d\n", road);
            } else if (car == 2) {
                printf("Car 2 is slowing down on road %d\n", road);
            }
        } else {
            if (car == 1) {
                printf("Car 1 is stopped on road %d\n", road);
            } else if (car == 2) {
                printf("Car 2 is stopped on road %d\n", road);
            }
        }
        change_light(road, (roads[road] + 1) % 3);
    }
    return 0;
}