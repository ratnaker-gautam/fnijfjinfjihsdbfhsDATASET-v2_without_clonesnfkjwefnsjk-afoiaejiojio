//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define NUM_INTERSECTIONS 20
#define NUM_LANES 2
#define RED_LIGHT_TIME 30
#define GREEN_LIGHT_TIME 60

typedef struct {
    int num_cars;
    int car_speed;
    int light_time;
    int light_state;
} Road;

void init_road(Road *road, int num_cars, int car_speed, int light_time) {
    road->num_cars = num_cars;
    road->car_speed = car_speed;
    road->light_time = light_time;
    road->light_state = 0;
}

void simulate_road(Road *road) {
    int i;

    for (i = 0; i < road->num_cars; i++) {
        if (road->light_state == 0) {
            if (road->car_speed > 0) {
                printf("Car %d is moving forward\n", i);
            } else {
                printf("Car %d is waiting for the red light\n", i);
            }
        } else {
            printf("Car %d is waiting for the green light\n", i);
        }
    }
}

int main() {
    int i;
    Road roads[NUM_ROADS];

    srand(time(NULL));

    for (i = 0; i < NUM_ROADS; i++) {
        init_road(&roads[i], rand() % NUM_CARS + 1, rand() % 100 + 1, rand() % 100 + 1);
    }

    while (1) {
        for (i = 0; i < NUM_ROADS; i++) {
            simulate_road(&roads[i]);
        }
    }

    return 0;
}