//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LANES 4
#define CARS 10
#define WAIT_TIME 1
#define SPEED_LIMIT 5
#define TICKS_PER_SECOND 100

typedef struct {
    int id;
    int speed;
    int lane;
} Car;

void init_cars(Car cars[]) {
    for (int i = 0; i < CARS; i++) {
        cars[i].id = i + 1;
        cars[i].speed = 0;
        cars[i].lane = (i % LANES);
    }
}

void print_cars(Car cars[]) {
    for (int i = 0; i < CARS; i++) {
        printf("Car %d is in lane %d\n", cars[i].id, cars[i].lane);
    }
}

void move_car(Car *car) {
    if (car->speed < SPEED_LIMIT) {
        car->speed++;
    }
}

void brake_car(Car *car) {
    if (car->speed > 0) {
        car->speed--;
    }
}

void accelerate_car(Car *car) {
    if (car->speed < SPEED_LIMIT) {
        car->speed++;
    }
}

void change_lane(Car *car, int new_lane) {
    car->lane = new_lane;
}

int main() {
    Car cars[CARS];
    init_cars(cars);

    int ticks = 0;
    while (ticks < 1000) {
        for (int i = 0; i < CARS; i++) {
            move_car(&cars[i]);
        }

        for (int i = 0; i < CARS; i++) {
            if (cars[i].speed > 0) {
                brake_car(&cars[i]);
            }
        }

        for (int i = 0; i < CARS; i++) {
            if (cars[i].speed < SPEED_LIMIT) {
                accelerate_car(&cars[i]);
            }
        }

        for (int i = 0; i < CARS; i++) {
            if (cars[i].speed == 0 && cars[i].lane!= 0) {
                change_lane(&cars[i], cars[i].lane - 1);
            }
        }

        for (int i = 0; i < CARS; i++) {
            if (cars[i].speed == 0 && cars[i].lane!= LANES - 1) {
                change_lane(&cars[i], cars[i].lane + 1);
            }
        }

        for (int i = 0; i < CARS; i++) {
            if (cars[i].speed == 0 && cars[i].lane == LANES - 1) {
                cars[i].speed = SPEED_LIMIT;
            }
        }

        ticks++;
        usleep(1000000 / TICKS_PER_SECOND);
    }

    return 0;
}