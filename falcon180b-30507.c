//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 3600
#define SPEED_LIMIT 50
#define TIME_PER_STEP 1

typedef struct {
    int id;
    int road;
    int speed;
    int position;
    int direction;
    int time_left;
} Car;

typedef struct {
    int length;
    int capacity;
    int cars_count;
} Road;

Road roads[MAX_ROADS];
Car cars[MAX_CARS];
int road_count = 0;
int car_count = 0;

int create_road(int length, int capacity) {
    road_count++;
    Road *road = &roads[road_count - 1];
    road->length = length;
    road->capacity = capacity;
    road->cars_count = 0;
    return road_count - 1;
}

int create_car(int road, int speed, int direction) {
    car_count++;
    Car *car = &cars[car_count - 1];
    car->id = car_count;
    car->road = road;
    car->speed = speed;
    car->position = 0;
    car->direction = direction;
    car->time_left = rand() % MAX_TIME;
    return car_count - 1;
}

void move_cars() {
    for (int i = 0; i < car_count; i++) {
        Car *car = &cars[i];
        Road *road = &roads[car->road];
        int distance = car->speed * TIME_PER_STEP;
        if (car->direction == 1) {
            if (car->position + distance <= road->length) {
                car->position += distance;
            } else {
                car->position = road->length;
            }
        } else {
            if (car->position - distance >= 0) {
                car->position -= distance;
            } else {
                car->position = 0;
            }
        }
        car->time_left--;
    }
}

void add_car_to_road(int road, int speed, int direction) {
    Road *road_ptr = &roads[road];
    if (road_ptr->cars_count < road_ptr->capacity) {
        create_car(road, speed, direction);
        road_ptr->cars_count++;
    }
}

int main() {
    srand(time(NULL));

    create_road(1000, 50);
    create_road(500, 30);

    for (int i = 0; i < 50; i++) {
        add_car_to_road(0, rand() % SPEED_LIMIT + 1, 1);
    }

    while (1) {
        move_cars();
        printf("Cars on road 0: %d\n", roads[0].cars_count);
        printf("Cars on road 1: %d\n", roads[1].cars_count);
        fflush(stdout);
        sleep(1);
    }

    return 0;
}