//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Traffic light controller struct
typedef struct {
    int state;
    int green_time;
    int yellow_time;
    int red_time;
} TrafficLight;

// Function to initialize a traffic light
void init_traffic_light(TrafficLight *light) {
    light->state = 0;
    light->green_time = 5;
    light->yellow_time = 2;
    light->red_time = 5;
}

// Function to update the traffic light state
void update_traffic_light(TrafficLight *light) {
    switch (light->state) {
        case 0: // Green
            light->green_time--;
            if (light->green_time == 0) {
                light->state = 1;
            }
            break;
        case 1: // Yellow
            light->yellow_time--;
            if (light->yellow_time == 0) {
                light->state = 2;
            }
            break;
        case 2: // Red
            light->red_time--;
            if (light->red_time == 0) {
                light->state = 0;
            }
            break;
    }
}

// Function to print the traffic light state
void print_traffic_light(TrafficLight *light) {
    switch (light->state) {
        case 0: // Green
            printf("Green\n");
            break;
        case 1: // Yellow
            printf("Yellow\n");
            break;
        case 2: // Red
            printf("Red\n");
            break;
    }
}

// Main function
int main() {
    TrafficLight light;
    init_traffic_light(&light);
    for (int i = 0; i < 10; i++) {
        update_traffic_light(&light);
        print_traffic_light(&light);
    }
    return 0;
}