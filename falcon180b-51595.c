//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROAD 100
#define MAX_CAR 100
#define MAX_WAIT 100

typedef struct {
    int car_num;
    int road_pos;
    int speed;
    int wait_time;
} Car;

typedef struct {
    int road_len;
    int road_cap;
    Car cars[MAX_CAR];
} Road;

void init_road(Road* road) {
    road->road_len = rand() % 101;
    road->road_cap = rand() % 101;
    for (int i = 0; i < MAX_CAR; i++) {
        road->cars[i].car_num = 0;
        road->cars[i].road_pos = 0;
        road->cars[i].speed = rand() % 11;
        road->cars[i].wait_time = rand() % 101;
    }
}

void car_move(Car* car, Road* road) {
    if (car->road_pos < road->road_len) {
        car->road_pos++;
        if (car->road_pos == road->road_len) {
            car->road_pos = 0;
        }
    }
    car->wait_time--;
    if (car->wait_time == 0) {
        printf("Car %d leaves the road.\n", car->car_num);
        car->car_num = 0;
    }
}

void car_enter(Car* car, Road* road) {
    car->road_pos = 0;
    car->wait_time = rand() % 101;
    printf("Car %d enters the road.\n", car->car_num);
}

int main() {
    srand(time(NULL));
    Road road;
    init_road(&road);
    while (1) {
        for (int i = 0; i < MAX_CAR; i++) {
            if (road.cars[i].car_num == 0) {
                road.cars[i].car_num = i + 1;
                road.cars[i].road_pos = 0;
                road.cars[i].speed = rand() % 11;
                road.cars[i].wait_time = rand() % 101;
                printf("Car %d enters the road.\n", road.cars[i].car_num);
            }
        }
        for (int i = 0; i < MAX_CAR; i++) {
            if (road.cars[i].car_num!= 0) {
                car_move(&road.cars[i], &road);
            }
        }
    }
    return 0;
}