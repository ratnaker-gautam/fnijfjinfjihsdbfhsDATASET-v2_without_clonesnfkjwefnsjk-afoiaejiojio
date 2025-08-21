//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 50
#define MAX_SPEED 100
#define MAX_DISTANCE 1000
#define TIME_INTERVAL 100

typedef struct {
    int x, y;
    int speed;
    int distance;
    int direction;
} Car;

void init_cars(Car* cars) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % NUM_ROADS;
        cars[i].y = rand() % NUM_ROADS;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].distance = rand() % MAX_DISTANCE + 1;
        cars[i].direction = rand() % 2;
    }
}

void print_cars(Car* cars) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d: (%d,%d) speed: %d distance: %d direction: %d\n", i, cars[i].x, cars[i].y, cars[i].speed, cars[i].distance, cars[i].direction);
    }
}

void move_cars(Car* cars) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        int dx = 0, dy = 0;
        if (cars[i].direction == 0) {
            dy = 1;
        } else {
            dy = -1;
        }
        if ((cars[i].x + dx) % NUM_ROADS == 0 && (cars[i].y + dy) % NUM_ROADS == 0) {
            cars[i].x += dx;
            cars[i].y += dy;
        } else {
            cars[i].speed = 0;
        }
        cars[i].distance += cars[i].speed;
        if (cars[i].distance >= cars[i].speed * TIME_INTERVAL) {
            cars[i].distance = 0;
        }
    }
}

int main() {
    Car cars[NUM_CARS];
    init_cars(cars);

    int i;
    for (i = 0; i < 1000; i++) {
        printf("Iteration %d:\n", i);
        print_cars(cars);
        move_cars(cars);
        printf("\n");
        fflush(stdout);
        sleep(1);
    }

    return 0;
}