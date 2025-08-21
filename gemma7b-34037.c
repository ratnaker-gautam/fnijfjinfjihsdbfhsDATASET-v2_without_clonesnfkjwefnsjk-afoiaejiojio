//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
    int x;
    int y;
    int direction;
    int speed;
    int color;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % 1000;
        cars[i].y = rand() % 1000;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5 + 1;
        cars[i].color = rand() % 5 + 1;
    }
}

void updateCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].x++;
                break;
            case 1:
                cars[i].y++;
                break;
            case 2:
                cars[i].x--;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        cars[i].x %= 1000;
        cars[i].y %= 1000;
    }
}

void drawCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: (x, y) = (%d, %d), direction = %d, speed = %d, color = %d\n", i + 1, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed, cars[i].color);
    }
}

int main() {
    initializeCars();
    updateCars();
    drawCars();

    return 0;
}