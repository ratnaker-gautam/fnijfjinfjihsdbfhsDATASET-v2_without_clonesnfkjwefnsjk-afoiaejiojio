//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define LANE_NUM 3
#define CAR_NUM 50
#define ROAD_LEN 500
#define TIME_INTERVAL 100

typedef struct {
    int id;
    int lane;
    int speed;
    int position;
    int direction;
} Car;

void init(Car cars[], int num) {
    for (int i = 0; i < num; i++) {
        cars[i].id = i + 1;
        cars[i].lane = rand() % LANE_NUM;
        cars[i].speed = rand() % 101;
        cars[i].position = -ROAD_LEN + i * ROAD_LEN / num;
        cars[i].direction = rand() % 2;
    }
}

void print_car(Car car) {
    printf("ID: %d, Lane: %d, Speed: %d, Position: %d, Direction: %d\n", car.id, car.lane, car.speed, car.position, car.direction);
}

void move_car(Car car, int time) {
    car.position += car.speed * time;
    if (car.position >= ROAD_LEN) {
        car.position = -ROAD_LEN;
        car.direction =!car.direction;
    }
}

void update_car(Car car, int time) {
    if (car.direction) {
        car.speed += time;
    } else {
        car.speed -= time;
    }
    car.speed = car.speed > 0? car.speed : 0;
}

int main() {
    srand(time(NULL));
    Car cars[CAR_NUM];
    init(cars, CAR_NUM);

    int time = 0;
    while (time < 10000) {
        printf("Time: %d\n", time);
        for (int i = 0; i < CAR_NUM; i++) {
            print_car(cars[i]);
        }
        move_car(cars[0], TIME_INTERVAL);
        for (int i = 1; i < CAR_NUM; i++) {
            move_car(cars[i], TIME_INTERVAL);
            if (cars[i].lane == cars[i - 1].lane) {
                update_car(cars[i], TIME_INTERVAL);
            }
        }
        time += TIME_INTERVAL;
    }

    return 0;
}