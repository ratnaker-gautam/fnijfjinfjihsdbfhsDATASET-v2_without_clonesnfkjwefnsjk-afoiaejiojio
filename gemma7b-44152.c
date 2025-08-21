//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 100

typedef struct Car {
    int x;
    int y;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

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
    }
}

void draw_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("(%d, %d) ", cars[i].x, cars[i].y);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % 10;
        cars[i].y = rand() % 10;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5;
    }

    for (int i = 0; i < 10; i++) {
        move_cars();
        draw_cars();
        sleep(1);
    }

    return 0;
}