//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
    int speed;
    int direction;
} Car;

#define NUM_CARS 100

Car cars[NUM_CARS];

void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % 1000;
        cars[i].y = rand() % 1000;
        cars[i].speed = rand() % 10;
        cars[i].direction = rand() % 4;
    }
}

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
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

        if (cars[i].x < 0 || cars[i].x > 1000) {
            cars[i].direction = rand() % 2;
        }
        if (cars[i].y < 0 || cars[i].y > 1000) {
            cars[i].direction = (rand() % 2) + 2;
        }
    }
}

void draw_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: (%d, %d)\n", i, cars[i].x, cars[i].y);
    }
}

int main() {
    srand(time(NULL));
    init_cars();

    for (int i = 0; i < 100; i++) {
        update_cars();
        draw_cars();
        printf("\n");
    }

    return 0;
}