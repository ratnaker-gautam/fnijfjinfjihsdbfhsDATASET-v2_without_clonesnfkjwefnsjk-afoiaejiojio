//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 100

typedef struct car {
    int position;
    int speed;
} car;

void initialize_road(car *cars) {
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
        int num_cars_at_position = 0;
        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].position == i) {
                num_cars_at_position++;
            }
        }
        if (num_cars_at_position > 0) {
            printf("%d", num_cars_at_position);
        } else {
            printf(".");
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    car cars[NUM_CARS];
    initialize_road(cars);

    while (1) {
        update_road(cars);
        print_road(cars);
    }

    return 0;
}