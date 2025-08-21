//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 5
#define MAX_GREEN_TIME 30

typedef struct {
    int road_id;
    int car_id;
    int wait_time;
    int position;
} Car;

typedef struct {
    int road_id;
    int green_time;
    int wait_time;
} Road;

void init_road(Road *road) {
    road->road_id = rand() % MAX_ROADS;
    road->green_time = rand() % MAX_GREEN_TIME;
    road->wait_time = 0;
}

void init_car(Car *car) {
    car->road_id = rand() % MAX_ROADS;
    car->car_id = rand() % MAX_CARS;
    car->wait_time = 0;
    car->position = 0;
}

void move_car(Car *car) {
    car->position += 1;
    if (car->position == car->wait_time) {
        car->wait_time = 0;
        car->position = 0;
    }
}

void print_road(Road *road) {
    printf("Road ID: %d\n", road->road_id);
    printf("Green Time: %d\n", road->green_time);
    printf("Wait Time: %d\n", road->wait_time);
}

void print_car(Car *car) {
    printf("Car ID: %d\n", car->car_id);
    printf("Road ID: %d\n", car->road_id);
    printf("Wait Time: %d\n", car->wait_time);
    printf("Position: %d\n", car->position);
}

int main() {
    srand(time(NULL));

    Road road;
    Car car;

    init_road(&road);
    init_car(&car);

    while (1) {
        printf("Road:\n");
        print_road(&road);

        printf("Car:\n");
        print_car(&car);

        if (road.green_time == 0) {
            if (car.wait_time == 0) {
                car.wait_time = rand() % MAX_WAIT_TIME;
            }
            move_car(&car);
        } else {
            road.green_time--;
        }

        if (road.green_time == 0) {
            road.green_time = rand() % MAX_GREEN_TIME;
        }

        if (car.position == car.wait_time) {
            car.wait_time = 0;
            car.position = 0;
        }
    }

    return 0;
}