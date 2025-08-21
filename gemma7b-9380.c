//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct car {
    char name[20];
    int speed;
    int direction;
    int x_position;
    int y_position;
    int status;
} car;

car cars[MAX_CARS];

void initialize_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].speed = 0;
        cars[i].direction = 0;
        cars[i].x_position = 0;
        cars[i].y_position = 0;
        cars[i].status = 0;
    }
}

void move_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].x_position++;
                break;
            case 1:
                cars[i].y_position++;
                break;
            case 2:
                cars[i].x_position--;
                break;
            case 3:
                cars[i].y_position--;
                break;
        }
    }
}

void update_car_status() {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].x_position >= 10 || cars[i].x_position <= 0) {
            cars[i].direction = 2;
        }
        if (cars[i].y_position >= 10 || cars[i].y_position <= 0) {
            cars[i].direction = 3;
        }
    }
}

int main() {
    initialize_cars();

    while (1) {
        move_cars();
        update_car_status();

        // Print car positions
        for (int i = 0; i < MAX_CARS; i++) {
            printf("%s is at (%d, %d)\n", cars[i].name, cars[i].x_position, cars[i].y_position);
        }

        sleep(1);
    }

    return 0;
}