//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 100
#define MAX_SPEED 10

typedef struct car {
    int position;
    int speed;
} car;

void initialize_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED;
    }
}

void update_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position -= ROAD_LENGTH;
        }
    }
}

void display_cars(car *cars) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf("=");
    }
    printf("\n");
    for (int i = 0; i < NUM_CARS; i++) {
        printf("|");
        for (int j = 0; j < cars[i].position && j < ROAD_LENGTH; j++) {
            printf(" ");
        }
        printf("X");
        for (int j = cars[i].position + 1; j < ROAD_LENGTH; j++) {
            printf(" ");
        }
        printf("|");
    }
    printf("\n");
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf("=");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    car cars[NUM_CARS];
    initialize_cars(cars);

    while (1) {
        update_cars(cars);
        display_cars(cars);
    }

    return 0;
}