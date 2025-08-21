//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define MAX_CARS 100
#define MAX_SPEED 10

typedef struct {
    int speed;
    int position;
} Car;

void initialize_road(Car *road, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        road[i].speed = rand() % MAX_SPEED + 1;
        road[i].position = rand() % ROAD_LENGTH;
    }
}

void move_cars(Car *road, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        road[i].position += road[i].speed;
        if (road[i].position >= ROAD_LENGTH) {
            road[i].position -= ROAD_LENGTH;
        }
    }
}

void draw_road(Car *road, int num_cars) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        int num_cars_at_position = 0;
        for (int j = 0; j < num_cars; j++) {
            if (road[j].position == i) {
                num_cars_at_position++;
            }
        }
        printf("%d", num_cars_at_position);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Car road[MAX_CARS];
    int num_cars = rand() % MAX_CARS + 1;

    initialize_road(road, num_cars);

    while (1) {
        move_cars(road, num_cars);
        draw_road(road, num_cars);
    }

    return 0;
}