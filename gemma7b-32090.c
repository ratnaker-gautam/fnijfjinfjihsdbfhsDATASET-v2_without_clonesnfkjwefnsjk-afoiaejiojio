//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct car {
    int x, y, direction, speed;
} car;

car cars[MAX_CARS];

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
                cars[i].y++;
                break;
            case 2:
                cars[i].x--;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        if (cars[i].x >= MAX_LANE || cars[i].x < 0) {
            cars[i].direction = (cars[i].direction + 1) % 4;
        }

        if (cars[i].y >= MAX_LANE || cars[i].y < 0) {
            cars[i].direction = (cars[i].direction + 1) % 4;
        }
    }
}

void draw_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("(");
        printf("%d, %d)", cars[i].x, cars[i].y);
        printf(") ");
    }
    printf("\n");
}

int main() {
    initialize_cars();

    for (int i = 0; i < 1000; i++) {
        move_cars();
        draw_cars();
    }

    return 0;
}