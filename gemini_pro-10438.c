//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10

typedef struct {
    int pos;
    int speed;
} car;

void init_road(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].pos = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 10;
    }
}

void update_road(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].pos += cars[i].speed;
        if (cars[i].pos >= ROAD_LENGTH) {
            cars[i].pos -= ROAD_LENGTH;
        }
    }
}

void draw_road(car *cars) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        int num_cars = 0;
        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].pos == i) {
                num_cars++;
            }
        }
        printf("%d", num_cars);
    }
    printf("\n");
}

int main() {
    car cars[NUM_CARS];
    init_road(cars);

    while (1) {
        update_road(cars);
        draw_road(cars);
        usleep(100000);
    }

    return 0;
}