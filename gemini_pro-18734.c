//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10
#define MAX_SPEED 10

typedef struct {
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED + 1;
    }
}

void move_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position -= ROAD_LENGTH;
        }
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
    initialize_cars();

    while (1) {
        move_cars();
        print_road();
        usleep(100000);
    }

    return 0;
}