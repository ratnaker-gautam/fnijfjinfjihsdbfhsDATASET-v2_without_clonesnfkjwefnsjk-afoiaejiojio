//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_INTERSECTIONS 10
#define MAX_TRAFFIC_LIGHT_CYCLES 10
#define CAR_SPEED 5

struct car {
    int id;
    int intersection;
    int arrival_time;
    int departure_time;
};

struct traffic_light {
    int id;
    int intersection;
    int cycle_time;
    int cycle_count;
    int current_cycle;
    int green_light_duration;
};

void initialize_cars(struct car cars[], int n) {
    for (int i = 0; i < n; i++) {
        cars[i].id = i;
        cars[i].intersection = rand() % MAX_INTERSECTIONS;
        cars[i].arrival_time = rand() % (MAX_TRAFFIC_LIGHT_CYCLES * CAR_SPEED);
        cars[i].departure_time = 0;
    }
}

void initialize_traffic_lights(struct traffic_light lights[], int n) {
    for (int i = 0; i < n; i++) {
        lights[i].id = i;
        lights[i].intersection = rand() % MAX_INTERSECTIONS;
        lights[i].cycle_time = rand() % (MAX_TRAFFIC_LIGHT_CYCLES * CAR_SPEED);
        lights[i].cycle_count = 0;
        lights[i].current_cycle = 0;
        lights[i].green_light_duration = rand() % (MAX_TRAFFIC_LIGHT_CYCLES * CAR_SPEED);
    }
}

void update_traffic_lights(struct traffic_light lights[], int n, int time) {
    for (int i = 0; i < n; i++) {
        if (lights[i].current_cycle == lights[i].cycle_count) {
            lights[i].current_cycle = 0;
            lights[i].cycle_count++;
        } else {
            lights[i].current_cycle++;
        }
    }
}

void update_cars(struct car cars[], int n, int time) {
    for (int i = 0; i < n; i++) {
        if (cars[i].arrival_time == time) {
            cars[i].departure_time = time + CAR_SPEED;
        }
    }
}

int main() {
    srand(time(NULL));

    struct car cars[MAX_CARS];
    initialize_cars(cars, MAX_CARS);

    struct traffic_light lights[MAX_TRAFFIC_LIGHT_CYCLES];
    initialize_traffic_lights(lights, MAX_TRAFFIC_LIGHT_CYCLES);

    int time = 0;
    while (time < MAX_TRAFFIC_LIGHT_CYCLES * CAR_SPEED) {
        update_traffic_lights(lights, MAX_TRAFFIC_LIGHT_CYCLES, time);
        update_cars(cars, MAX_CARS, time);
        time++;
    }

    return 0;
}