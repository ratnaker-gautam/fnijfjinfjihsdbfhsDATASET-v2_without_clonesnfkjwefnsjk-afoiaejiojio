//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define NUM_LANE 3
#define MAX_CARS 5

typedef struct Car {
    int position;
    int lane;
    int speed;
} Car;

void move_cars(Car *cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position++;
        switch (cars[i].lane) {
            case 0:
                if (cars[i].position % 5 == 0) {
                    cars[i].lane = 1;
                }
                break;
            case 1:
                if (cars[i].position % 3 == 0) {
                    cars[i].lane = 2;
                }
                break;
            case 2:
                if (cars[i].position % 2 == 0) {
                    cars[i].lane = 0;
                }
                break;
        }
    }
}

int main() {
    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = 0;
        cars[i].lane = 0;
        cars[i].speed = rand() % 5 + 1;
    }

    int time = 0;
    while (time < 10) {
        move_cars(cars);
        time++;
    }

    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d position: %d, lane: %d\n", i, cars[i].position, cars[i].lane);
    }

    return 0;
}