//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 1000
#define NUM_CARS 100

typedef struct {
    int position;
    int speed;
} car;

void init_road(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 10 + 1;
    }
}

void update_road(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = 0;
        }
    }
}

void print_road(car *cars) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        int num_cars = 0;
        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].position == i) {
                num_cars++;
            }
        }
        printf("%d", num_cars);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    car cars[NUM_CARS];
    init_road(cars);

    for (int i = 0; i < 1000; i++) {
        update_road(cars);
        print_road(cars);
    }

    return 0;
}