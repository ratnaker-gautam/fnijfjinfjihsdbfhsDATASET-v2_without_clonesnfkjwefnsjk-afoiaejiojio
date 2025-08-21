//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROAD_LENGTH 100
#define MAX_NUM_CARS 100
#define MAX_CAR_SPEED 10

typedef struct {
    int position;
    int speed;
} Car;

typedef struct {
    Car cars[MAX_NUM_CARS];
    int num_cars;
} Road;

void init_road(Road *road) {
    road->num_cars = 0;
    for (int i = 0; i < MAX_NUM_CARS; i++) {
        road->cars[i].position = 0;
        road->cars[i].speed = 0;
    }
}

void add_car(Road *road, int position, int speed) {
    if (road->num_cars < MAX_NUM_CARS) {
        road->cars[road->num_cars].position = position;
        road->cars[road->num_cars].speed = speed;
        road->num_cars++;
    }
}

void update_road(Road *road) {
    for (int i = 0; i < road->num_cars; i++) {
        road->cars[i].position += road->cars[i].speed;
        if (road->cars[i].position >= MAX_ROAD_LENGTH) {
            road->cars[i].position = 0;
        }
    }
}

void print_road(Road *road) {
    for (int i = 0; i < MAX_ROAD_LENGTH; i++) {
        int num_cars_at_position = 0;
        for (int j = 0; j < road->num_cars; j++) {
            if (road->cars[j].position == i) {
                num_cars_at_position++;
            }
        }
        printf("%d", num_cars_at_position);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Road road;
    init_road(&road);

    // Add some cars to the road
    for (int i = 0; i < 10; i++) {
        add_car(&road, rand() % MAX_ROAD_LENGTH, rand() % MAX_CAR_SPEED);
    }

    // Update the road for 100 time steps
    for (int i = 0; i < 100; i++) {
        update_road(&road);
        print_road(&road);
    }

    return 0;
}