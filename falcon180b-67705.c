//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define RADIUS 500
#define PI 3.14159
#define MAX_CARS 100
#define MAX_WAIT_TIME 10
#define MIN_WAIT_TIME 2
#define DELTA_T 0.2

typedef struct {
    double x, y;
    int speed;
    int heading;
    int wait_time;
    int status;
} car_t;

void init_car(car_t *car) {
    car->x = RADIUS + rand() % (2 * RADIUS);
    car->y = RADIUS + rand() % (2 * RADIUS);
    car->speed = rand() % 11 + 5;
    car->heading = rand() % 360;
    car->wait_time = rand() % (MAX_WAIT_TIME - MIN_WAIT_TIME) + MIN_WAIT_TIME;
    car->status = 1;
}

void move_car(car_t *car, int delta_t) {
    double dx = cos(car->heading * PI / 180) * car->speed * delta_t;
    double dy = sin(car->heading * PI / 180) * car->speed * delta_t;
    car->x += dx;
    car->y += dy;
    if (sqrt(dx * dx + dy * dy) >= car->speed * delta_t) {
        car->x += dx;
        car->y += dy;
    }
    if (car->x > 2 * RADIUS) {
        car->x = -RADIUS;
    }
    if (car->y > 2 * RADIUS) {
        car->y = -RADIUS;
    }
    if (car->x < -RADIUS) {
        car->x = 2 * RADIUS;
    }
    if (car->y < -RADIUS) {
        car->y = 2 * RADIUS;
    }
}

void update_car(car_t *car, int delta_t) {
    if (car->status == 1) {
        move_car(car, delta_t);
    } else {
        car->wait_time -= delta_t;
        if (car->wait_time <= 0) {
            car->status = 1;
            car->wait_time = rand() % (MAX_WAIT_TIME - MIN_WAIT_TIME) + MIN_WAIT_TIME;
        }
    }
}

int main() {
    srand(time(NULL));
    car_t cars[MAX_CARS];
    int num_cars = 0;
    for (int i = 0; i < MAX_CARS; i++) {
        init_car(&cars[i]);
        num_cars++;
    }
    while (1) {
        for (int i = 0; i < num_cars; i++) {
            update_car(&cars[i], DELTA_T);
        }
        system("clear");
        printf("Traffic Flow Simulation\n");
        for (int i = 0; i < num_cars; i++) {
            printf("Car %d: (%d, %d) Speed: %d Heading: %d\n", i + 1, cars[i].x, cars[i].y, cars[i].speed, cars[i].heading);
        }
        fflush(stdout);
        usleep(100000);
    }
    return 0;
}