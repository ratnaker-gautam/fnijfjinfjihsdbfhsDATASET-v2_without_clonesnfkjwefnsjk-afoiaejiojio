//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 100
#define MAX_SPEED 10

typedef struct {
    int x;
    int y;
    int speed;
} Car;

Car cars[MAX_CARS];
int num_cars;

void init_cars() {
    for (int i = 0; i < num_cars; i++) {
        cars[i].x = rand() % 100;
        cars[i].y = rand() % 100;
        cars[i].speed = rand() % MAX_SPEED;
    }
}

void update_cars() {
    for (int i = 0; i < num_cars; i++) {
        cars[i].x += cars[i].speed;
        cars[i].y += cars[i].speed;

        // Bounce off the walls
        if (cars[i].x < 0 || cars[i].x > 100) {
            cars[i].speed = -cars[i].speed;
        }
        if (cars[i].y < 0 || cars[i].y > 100) {
            cars[i].speed = -cars[i].speed;
        }
    }
}

void draw_cars() {
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d: (%d, %d)\n", i, cars[i].x, cars[i].y);
    }
}

int main() {
    num_cars = 10;
    init_cars();

    for (int i = 0; i < 100; i++) {
        update_cars();
        draw_cars();
    }

    return 0;
}