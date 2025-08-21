//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CARS 200
#define MAX_SPEED 5
#define MIN_SPEED 1
#define RED_LIGHT_DURATION 1000 // milliseconds
#define GREEN_LIGHT_DURATION 5000 // milliseconds
#define YELLOW_LIGHT_DURATION 2000 // milliseconds

typedef struct {
    int row;
    int col;
    int speed;
    time_t last_update;
} Car;

void init_cars(Car cars[]) {
    int i;
    time_t current_time = time(NULL);
    srand(current_time);

    for (i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % NUM_ROWS;
        cars[i].col = rand() % NUM_COLS;
        cars[i].speed = MIN_SPEED + rand() % (MAX_SPEED - MIN_SPEED + 1);
        cars[i].last_update = current_time;
    }
}

void print_car(Car car) {
    printf("car at (%d, %d) with speed %d\n", car.row, car.col, car.speed);
}

void print_cars(Car cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        print_car(cars[i]);
    }
}

void update_cars(Car cars[]) {
    time_t current_time = time(NULL);
    int i;

    for (i = 0; i < NUM_CARS; i++) {
        if (current_time - cars[i].last_update >= GREEN_LIGHT_DURATION) {
            // red light
            cars[i].speed = 0;
        } else if (current_time - cars[i].last_update >= YELLOW_LIGHT_DURATION) {
            // yellow light
            cars[i].speed = MIN_SPEED;
        } else {
            // green light
            cars[i].speed = MAX_SPEED;
        }

        cars[i].last_update = current_time;
    }
}

int main(int argc, char **argv) {
    Car cars[NUM_CARS];
    init_cars(cars);

    while (1) {
        system("clear");
        print_cars(cars);
        update_cars(cars);
        sleep(1);
    }

    return 0;
}