//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10

typedef struct car {
    int position;
    int direction;
    int speed;
} car;

car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = i;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
    }
}

void updateCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].position++;
                break;
            case 1:
                cars[i].position--;
                break;
        }

        if (cars[i].position > 9) {
            cars[i].direction = 1;
        }

        if (cars[i].position < 0) {
            cars[i].direction = 0;
        }

        cars[i].speed--;
        if (cars[i].speed <= 0) {
            cars[i].speed = rand() % 5 + 1;
        }
    }
}

void drawCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("%d ", cars[i].position);
    }
    printf("\n");
}

int main() {
    initializeCars();
    updateCars();
    drawCars();

    return 0;
}