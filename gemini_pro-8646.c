//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 10

typedef struct {
    int x;
    int speed;
} car;

car cars[NUM_CARS];

void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED + 1;
    }
}

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x += cars[i].speed;

        if (cars[i].x >= ROAD_LENGTH) {
            cars[i].x = 0;
        }
    }
}

void draw_cars() {
    printf("\n");
    for (int i = 0; i < NUM_CARS; i++) {
        for (int j = 0; j < cars[i].x; j++) {
            printf(" ");
        }
        printf("o");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    init_cars();

    while (1) {
        update_cars();
        draw_cars();
        usleep(100000);
    }

    return 0;
}