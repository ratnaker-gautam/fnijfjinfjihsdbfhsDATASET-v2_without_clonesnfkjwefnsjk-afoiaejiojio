//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5
#define MAX_LANE 3

typedef struct Car {
    int x, y, direction, speed;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % MAX_LANE;
        cars[i].y = rand() % MAX_LANE;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
    }
}

void moveCars() {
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

        cars[i].speed--;
        if (cars[i].speed == 0) {
            cars[i].direction = rand() % 2;
            cars[i].speed = rand() % 5 + 1;
        }
    }
}

void drawCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("%d ", cars[i].x);
        printf("%d ", cars[i].y);
        printf(" ");
    }

    printf("\n");
}

int main() {
    initializeCars();
    moveCars();
    drawCars();

    return 0;
}