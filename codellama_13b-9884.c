//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_LANES 3
#define MAX_TRAFFIC_LIGHT_DURATION 30

typedef struct {
    int car_id;
    int lane;
    int time_arrived;
    int time_left;
} Car;

int main() {
    srand(time(NULL));

    // Initialize the traffic light
    int traffic_light_duration = MAX_TRAFFIC_LIGHT_DURATION;
    int current_lane = 0;

    // Initialize the cars
    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].car_id = i;
        cars[i].lane = rand() % MAX_LANES;
        cars[i].time_arrived = rand() % traffic_light_duration;
        cars[i].time_left = rand() % traffic_light_duration;
    }

    // Simulate the traffic flow
    while (traffic_light_duration > 0) {
        // Update the traffic light
        traffic_light_duration--;
        if (traffic_light_duration == 0) {
            current_lane = (current_lane + 1) % MAX_LANES;
            traffic_light_duration = MAX_TRAFFIC_LIGHT_DURATION;
        }

        // Update the cars
        for (int i = 0; i < MAX_CARS; i++) {
            Car* car = &cars[i];
            if (car->time_left > 0) {
                car->time_left--;
            } else {
                car->time_left = rand() % traffic_light_duration;
                car->lane = current_lane;
            }
        }
    }

    // Print the results
    for (int i = 0; i < MAX_CARS; i++) {
        Car* car = &cars[i];
        printf("Car %d arrived at lane %d at time %d and left at time %d\n", car->car_id, car->lane, car->time_arrived, car->time_left);
    }

    return 0;
}