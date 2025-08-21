//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 10
#define NUM_CARS 10
#define MIN_SPEED 1
#define MAX_SPEED 5

typedef struct {
    int id;
    int speed;
    int position;
} Car;

void generate_speed(Car *car) {
    car->speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
}

void update_position(Car *car) {
    car->position += car->speed;

    if (car->position > ROAD_LENGTH) {
        car->position -= ROAD_LENGTH;
    }
}

void print_cars(Car cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: position %d, speed %d\n", cars[i].id, cars[i].position, cars[i].speed);
    }
}

int main() {
    srand(time(NULL));

    Car cars[NUM_CARS];

    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        generate_speed(&cars[i]);
        cars[i].position = 0;
    }

    while (1) {
        for (int i = 0; i < NUM_CARS; i++) {
            update_position(&cars[i]);
        }

        print_cars(cars);

        for (int i = 0; i < NUM_CARS; i++) {
            if (i < NUM_CARS - 1 && cars[i].position == cars[i + 1].position) {
                int temp_speed = cars[i].speed;
                cars[i].speed = cars[i + 1].speed;
                cars[i + 1].speed = temp_speed;
            }
        }

        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].position == 0) {
                generate_speed(&cars[i]);
            }
        }

        usleep(100000);
    }

    return 0;
}