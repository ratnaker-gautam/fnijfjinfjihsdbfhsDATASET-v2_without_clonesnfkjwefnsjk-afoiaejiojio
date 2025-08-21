//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GREEN_DURATION 5    // Duration of green light in seconds
#define YELLOW_DURATION 2   // Duration of yellow light in seconds
#define RED_DURATION 5      // Duration of red light in seconds

typedef enum {
    GREEN,
    YELLOW,
    RED,
    OFF
} TrafficLightState;

typedef struct {
    TrafficLightState current_state;
    int green_time;
    int yellow_time;
    int red_time;
} TrafficLight;

void initializeTrafficLight(TrafficLight *light, int green, int yellow, int red) {
    light->current_state = RED; // Start with red light
    light->green_time = green;
    light->yellow_time = yellow;
    light->red_time = red;
}

void updateTrafficLight(TrafficLight *light) {
    switch (light->current_state) {
        case GREEN:
            printf("Green light ON\n");
            sleep(light->green_time);
            light->current_state = YELLOW;
            break;
        case YELLOW:
            printf("Yellow light ON\n");
            sleep(light->yellow_time);
            light->current_state = RED;
            break;
        case RED:
            printf("Red light ON\n");
            sleep(light->red_time);
            light->current_state = GREEN;
            break;
        default:
            printf("Traffic light is OFF\n");
            break;
    }
}

void printTrafficLightState(TrafficLight *light) {
    switch (light->current_state) {
        case GREEN:
            printf("Current state: GREEN\n");
            break;
        case YELLOW:
            printf("Current state: YELLOW\n");
            break;
        case RED:
            printf("Current state: RED\n");
            break;
        case OFF:
            printf("Current state: OFF\n");
            break;
    }
}

int main() {
    TrafficLight traffic_light;
    
    // Initialize the traffic light with custom durations.
    initializeTrafficLight(&traffic_light, GREEN_DURATION, YELLOW_DURATION, RED_DURATION);
    
    while (1) {
        printTrafficLightState(&traffic_light);
        updateTrafficLight(&traffic_light);
    }

    return 0;
}