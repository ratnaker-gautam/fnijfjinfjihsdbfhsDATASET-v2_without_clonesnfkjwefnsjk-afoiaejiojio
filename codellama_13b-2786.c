//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_ROADS 5
#define MAX_LANES 3
#define MAX_TRAFFIC_LIGHTS 5

typedef struct {
    int id;
    int road;
    int lane;
    int speed;
    int arrival_time;
} car_t;

typedef struct {
    int id;
    int road;
    int lane;
    int speed;
    int duration;
} traffic_light_t;

int main() {
    srand(time(NULL));

    car_t cars[MAX_CARS];
    traffic_light_t traffic_lights[MAX_TRAFFIC_LIGHTS];

    // Initialize cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].road = rand() % MAX_ROADS;
        cars[i].lane = rand() % MAX_LANES;
        cars[i].speed = rand() % 100 + 1;
        cars[i].arrival_time = rand() % 100 + 1;
    }

    // Initialize traffic lights
    for (int i = 0; i < MAX_TRAFFIC_LIGHTS; i++) {
        traffic_lights[i].id = i;
        traffic_lights[i].road = rand() % MAX_ROADS;
        traffic_lights[i].lane = rand() % MAX_LANES;
        traffic_lights[i].speed = rand() % 100 + 1;
        traffic_lights[i].duration = rand() % 10 + 1;
    }

    // Simulate traffic flow
    for (int i = 0; i < MAX_CARS; i++) {
        // Calculate time to cross road
        int time_to_cross_road = cars[i].speed * 10;

        // Calculate time to reach traffic light
        int time_to_reach_traffic_light = 0;
        for (int j = 0; j < MAX_TRAFFIC_LIGHTS; j++) {
            if (cars[i].road == traffic_lights[j].road && cars[i].lane == traffic_lights[j].lane) {
                time_to_reach_traffic_light = traffic_lights[j].speed * traffic_lights[j].duration;
            }
        }

        // Calculate total time to cross road
        int total_time_to_cross_road = time_to_cross_road + time_to_reach_traffic_light;

        // Update arrival time
        cars[i].arrival_time += total_time_to_cross_road;
    }

    // Print arrival times
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d will arrive at %d\n", cars[i].id, cars[i].arrival_time);
    }

    return 0;
}