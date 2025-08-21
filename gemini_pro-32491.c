//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_CARS 100

typedef struct car {
    int x, y;
    int speed;
    int direction; // 0 = up, 1 = right, 2 = down, 3 = left
} car;

car cars[MAX_CARS];
int num_cars = 0;

void init_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % WIDTH;
        cars[i].y = rand() % HEIGHT;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 4;
    }
}

void move_cars() {
    for (int i = 0; i < num_cars; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].y -= cars[i].speed;
                if (cars[i].y < 0) {
                    cars[i].y = HEIGHT - 1;
                }
                break;
            case 1:
                cars[i].x += cars[i].speed;
                if (cars[i].x > WIDTH - 1) {
                    cars[i].x = 0;
                }
                break;
            case 2:
                cars[i].y += cars[i].speed;
                if (cars[i].y > HEIGHT - 1) {
                    cars[i].y = 0;
                }
                break;
            case 3:
                cars[i].x -= cars[i].speed;
                if (cars[i].x < 0) {
                    cars[i].x = WIDTH - 1;
                }
                break;
        }
    }
}

void draw_cars() {
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d: (%d, %d)\n", i, cars[i].x, cars[i].y);
    }
}

int main() {
    srand(time(NULL));
    init_cars();

    while (1) {
        move_cars();
        draw_cars();
    }

    return 0;
}