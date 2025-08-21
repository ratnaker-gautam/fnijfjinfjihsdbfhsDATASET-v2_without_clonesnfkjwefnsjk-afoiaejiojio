//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define MAX_CARS_PER_LANE 5
#define NUM_LANES 3
#define MAX_SPEED 100
#define TRAFFIC_LIGHT_DURATION 30

typedef struct {
    int x;
    int y;
    int speed;
    int lane;
    int direction;
} Car;

void print_traffic_light(int traffic_light) {
    if (traffic_light == 0) {
        printf("|-----------|-----------|-----------|\n");
    } else {
        printf("|           |           |           |\n");
    }
}

void print_cars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        printf("|%d|", cars[i].x);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Car cars[NUM_CARS];
    int num_cars = 0;
    int traffic_light = 0;

    while (1) {
        print_traffic_light(traffic_light);

        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].x < MAX_SPEED) {
                cars[i].x += 1;
            } else {
                cars[i].x = 0;
            }
        }

        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].x == 0) {
                cars[i].lane = rand() % NUM_LANES;
                cars[i].direction = rand() % 2;
                cars[i].speed = rand() % MAX_SPEED;
                num_cars++;
            }
        }

        print_cars(cars, num_cars);

        if (num_cars >= MAX_CARS_PER_LANE) {
            traffic_light = 1;
        } else {
            traffic_light = 0;
        }

        sleep(TRAFFIC_LIGHT_DURATION);
    }

    return 0;
}