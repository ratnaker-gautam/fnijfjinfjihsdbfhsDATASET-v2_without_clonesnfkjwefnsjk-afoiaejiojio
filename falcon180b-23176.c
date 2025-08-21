//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_WIDTH 80
#define ROAD_HEIGHT 20
#define NUM_ROADS 3
#define NUM_CARS 20
#define CAR_WIDTH 4
#define CAR_HEIGHT 8
#define CAR_SPEED 2
#define DELAY 100

typedef struct {
    int x, y;
    int speed;
    int direction;
} Car;

void init_road(int road_num) {
    printf("Initializing road %d...\n", road_num);
    for (int i = 0; i < ROAD_WIDTH; i++) {
        printf("-");
    }
    printf("\n");
}

void draw_car(Car car) {
    printf(" ");
    for (int i = 0; i < car.speed; i++) {
        printf("-");
    }
}

void move_car(Car *car) {
    if (car->direction == 1) {
        car->x += car->speed;
    } else {
        car->x -= car->speed;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_ROADS; i++) {
        init_road(i);
    }

    Car cars[NUM_CARS];

    for (int i = 0; i < NUM_CARS; i++) {
        int road_num = rand() % NUM_ROADS;
        int x = rand() % ROAD_WIDTH;
        int y = rand() % ROAD_HEIGHT;
        cars[i].x = x;
        cars[i].y = y;
        cars[i].speed = CAR_SPEED;
        cars[i].direction = rand() % 2;
    }

    while (1) {
        system("clear");

        for (int i = 0; i < NUM_ROADS; i++) {
            init_road(i);
        }

        for (int i = 0; i < NUM_CARS; i++) {
            move_car(&cars[i]);
            draw_car(cars[i]);
        }

        usleep(DELAY * 1000);
    }

    return 0;
}