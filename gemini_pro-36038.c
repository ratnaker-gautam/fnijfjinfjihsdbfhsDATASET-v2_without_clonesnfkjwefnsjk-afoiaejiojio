//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_WIDTH 100
#define ROAD_LENGTH 1000

typedef struct {
    int x, y;
    int speed;
    int direction;
} Car;

Car cars[100];
int numCars = 0;

void initCars() {
    for (int i = 0; i < numCars; i++) {
        cars[i].x = rand() % ROAD_WIDTH;
        cars[i].y = rand() % ROAD_LENGTH;
        cars[i].speed = 1 + rand() % 5;
        cars[i].direction = rand() % 4;
    }
}

void moveCars() {
    for (int i = 0; i < numCars; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].x += cars[i].speed;
                break;
            case 1:
                cars[i].x -= cars[i].speed;
                break;
            case 2:
                cars[i].y += cars[i].speed;
                break;
            case 3:
                cars[i].y -= cars[i].speed;
                break;
        }

        if (cars[i].x < 0 || cars[i].x > ROAD_WIDTH || cars[i].y < 0 || cars[i].y > ROAD_LENGTH) {
            cars[i].direction = rand() % 4;
        }
    }
}

void drawCars() {
    for (int i = 0; i < numCars; i++) {
        printf("(%d, %d)\n", cars[i].x, cars[i].y);
    }
}

int main() {
    srand(time(NULL));

    numCars = 100;
    initCars();

    while (1) {
        moveCars();
        drawCars();
    }

    return 0;
}