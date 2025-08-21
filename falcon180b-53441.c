//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

// Function to initialize the traffic light system
void init_traffic_light(int *light_state, int *light_duration, int *pedestrian_duration) {
    *light_state = RED_LIGHT;
    *light_duration = 30; // seconds
    *pedestrian_duration = 10; // seconds
}

// Function to update the traffic light state
void update_traffic_light(int *light_state, int *light_duration, int *pedestrian_duration) {
    switch (*light_state) {
        case RED_LIGHT:
            (*light_duration)--;
            if (*light_duration == 0) {
                *light_state = GREEN_LIGHT;
                *light_duration = 30; // seconds
            }
            break;
        case YELLOW_LIGHT:
            (*light_duration)--;
            if (*light_duration == 0) {
                *light_state = RED_LIGHT;
                *light_duration = 30; // seconds
            }
            break;
        case GREEN_LIGHT:
            (*light_duration)--;
            if (*light_duration == 0) {
                *light_state = YELLOW_LIGHT;
                *light_duration = 5; // seconds
            }
            break;
        case PEDESTRIAN_LIGHT:
            (*pedestrian_duration)--;
            if (*pedestrian_duration == 0) {
                *light_state = GREEN_LIGHT;
                *light_duration = 30; // seconds
            }
            break;
    }
}

// Function to display the current traffic light state
void display_traffic_light(int light_state) {
    switch (light_state) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
        case PEDESTRIAN_LIGHT:
            printf("Pedestrian light\n");
            break;
    }
}

int main() {
    int light_state, light_duration, pedestrian_duration;
    init_traffic_light(&light_state, &light_duration, &pedestrian_duration);

    while (1) {
        update_traffic_light(&light_state, &light_duration, &pedestrian_duration);
        display_traffic_light(light_state);
        sleep(1); // Sleep for 1 second before updating the state again
    }

    return 0;
}