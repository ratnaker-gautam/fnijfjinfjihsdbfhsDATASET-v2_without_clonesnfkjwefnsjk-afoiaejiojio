//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_SIZE 50
#define CARS_COUNT 4
#define TIME_STEPS 10

typedef struct {
    char id;
    int position;
} car_t;

void print_road(int road[ROAD_SIZE]) {
    for (int i = 0; i < ROAD_SIZE; ++i) {
        if (i == 0) printf("[");
        if (i > 0 && i % 10 == 0) printf(", ");
        printf("%d", road[i]);
        if (i == ROAD_SIZE - 1) printf("]\n");
    }
}

void move_cars(car_t cars[CARS_COUNT], int road[ROAD_SIZE]) {
    for (int i = 0; i < CARS_COUNT; ++i) {
        int next_position = cars[i].position + (1 + rand() % 3) - 1;
        if (next_position >= 0 && next_position < ROAD_SIZE) {
            road[cars[i].position] = 0;
            cars[i].position = next_position;
            road[next_position] = 1;
        }
    }
}

void init_cars(car_t cars[CARS_COUNT], int road[ROAD_SIZE], int initial_state[ROAD_SIZE]) {
    for (int i = 0; i < CARS_COUNT; ++i) {
        cars[i].id = 'A' + i;
        cars[i].position = initial_state[i];
        road[cars[i].position] = 1;
    }
}

int main() {
    srand(time(NULL));

    int initial_state[ROAD_SIZE] = {10, 25, 32, 36, 39, 42, 45, 48, 50};

    int road[ROAD_SIZE] = {0};
    car_t cars[CARS_COUNT];

    init_cars(cars, road, initial_state);

    for (int i = 0; i < TIME_STEPS; ++i) {
        print_road(road);
        move_cars(cars, road);
        usleep(500000); // simulate 0.5 seconds between time steps
    }

    return 0;
}