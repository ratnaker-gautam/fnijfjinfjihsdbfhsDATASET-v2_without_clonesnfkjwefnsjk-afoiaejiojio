//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct car {
    int lane;
    int position;
    int speed;
} car;

void move_cars(car *cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position++;
        switch (cars[i].lane) {
            case 0:
                if (cars[i].position >= MAX_LANE) {
                    cars[i].lane = 1;
                    cars[i].position = 0;
                }
                break;
            case 1:
                if (cars[i].position >= MAX_LANE) {
                    cars[i].lane = 2;
                    cars[i].position = 0;
                }
                break;
            case 2:
                if (cars[i].position >= MAX_LANE) {
                    cars[i].lane = 0;
                    cars[i].position = MAX_LANE - 1;
                }
                break;
        }
    }
}

int main() {
    car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % MAX_LANE;
        cars[i].speed = rand() % 5 + 1;
    }

    time_t start_time = time(NULL);
    while (time(NULL) - start_time < 10) {
        move_cars(cars);
        sleep(1);
    }

    return 0;
}