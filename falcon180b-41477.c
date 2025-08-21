//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 20

typedef struct {
    int state;
    int duration;
    time_t start_time;
} TrafficLight;

// Function to update the state of the traffic light
void update_traffic_light(TrafficLight* light) {
    time_t current_time = time(NULL);

    // Check if the current state has expired
    if (light->state!= GREEN_LIGHT &&
        difftime(current_time, light->start_time) >= light->duration) {
        light->state = (light->state + 1) % 3;
        light->start_time = current_time;
    }
}

// Function to display the current state of the traffic light
void display_traffic_light(int state) {
    switch (state) {
        case RED_LIGHT:
            printf("The traffic light is red.\n");
            break;
        case YELLOW_LIGHT:
            printf("The traffic light is yellow.\n");
            break;
        case GREEN_LIGHT:
            printf("The traffic light is green.\n");
            break;
        default:
            printf("Invalid traffic light state.\n");
            break;
    }
}

int main() {
    // Initialize the traffic light
    TrafficLight light = {
       .state = RED_LIGHT,
       .duration = RED_DURATION,
       .start_time = time(NULL)
    };

    // Simulate the traffic light for 60 seconds
    for (int i = 0; i < 60; i++) {
        update_traffic_light(&light);
        display_traffic_light(light.state);
        sleep(1);
    }

    return 0;
}