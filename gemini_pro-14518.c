//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10

typedef struct {
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];

void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 5 + 1;
    }
}

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = 0;
        }
    }
}

void print_road() {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        bool car_at_position = false;
        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].position == i) {
                car_at_position = true;
                break;
            }
        }
        if (car_at_position) {
            printf("#");
        } else {
            printf(".");
        }
    }
    printf("\n");
}

int main() {
    init_cars();

    for (int i = 0; i < 1000; i++) {
        update_cars();
        print_road();
    }

    return 0;
}