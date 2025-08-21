//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
    int x, y, direction, speed;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = 0;
        cars[i].y = 0;
        cars[i].direction = 0;
        cars[i].speed = 0;
    }
}

void move_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].x++;
                break;
            case 1:
                cars[i].x--;
                break;
            case 2:
                cars[i].y++;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        cars[i].speed++;
        if (cars[i].speed > 5) {
            cars[i].speed = 5;
        }
    }
}

void draw_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: (%d, %d) direction %d speed %d\n", i + 1, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
    }
}

int main() {
    initialize_cars();
    move_cars();
    draw_cars();

    return 0;
}