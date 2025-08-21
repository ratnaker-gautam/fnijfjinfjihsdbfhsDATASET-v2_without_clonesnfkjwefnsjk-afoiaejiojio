//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 1000
#define NUM_CARS 100

typedef struct car {
    int position;
    int speed;
} car;

car cars[NUM_CARS];

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 10 + 1;
    }
}

void print_road() {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        int num_cars_at_position = 0;
        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].position == i) {
                num_cars_at_position++;
            }
        }
        printf("%d", num_cars_at_position);
    }
    printf("\n");
}

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position -= ROAD_LENGTH;
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_cars();
    while (1) {
        print_road();
        update_cars();
    }
    return 0;
}