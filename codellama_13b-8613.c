//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: optimized
/* Traffic Flow Simulation Example Program */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_TRAFFIC_LIGHTS 10
#define TIME_STEP 10

struct Car {
    int id;
    int speed;
    int time_arrival;
    int time_departure;
};

struct TrafficLight {
    int id;
    int time_red;
    int time_yellow;
    int time_green;
};

void simulate_traffic(int num_cars, int num_traffic_lights, int time_step) {
    struct Car cars[num_cars];
    struct TrafficLight traffic_lights[num_traffic_lights];

    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i;
        cars[i].speed = 10 + (rand() % 20);
        cars[i].time_arrival = (rand() % 100);
        cars[i].time_departure = cars[i].time_arrival + (cars[i].speed * TIME_STEP);
    }

    for (int i = 0; i < num_traffic_lights; i++) {
        traffic_lights[i].id = i;
        traffic_lights[i].time_red = (rand() % 10);
        traffic_lights[i].time_yellow = (rand() % 10);
        traffic_lights[i].time_green = (rand() % 10);
    }

    int time = 0;
    while (1) {
        for (int i = 0; i < num_cars; i++) {
            if (time == cars[i].time_departure) {
                printf("Car %d is departing\n", cars[i].id);
            }
        }

        for (int i = 0; i < num_traffic_lights; i++) {
            if (time == traffic_lights[i].time_green) {
                printf("Traffic light %d is green\n", traffic_lights[i].id);
            }
        }

        time += TIME_STEP;
    }
}

int main() {
    srand(time(NULL));
    simulate_traffic(MAX_CARS, MAX_TRAFFIC_LIGHTS, TIME_STEP);
    return 0;
}