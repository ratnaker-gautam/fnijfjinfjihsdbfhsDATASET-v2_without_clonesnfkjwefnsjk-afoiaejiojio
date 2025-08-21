//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define the duration of each light
#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20

// Define the states of the traffic light
typedef enum {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
} TrafficLightState;

// Define the traffic light
typedef struct {
    TrafficLightState state;
    int duration;
    bool transition;
} TrafficLight;

// Initialize the traffic light
void init_traffic_light(TrafficLight* light) {
    light->state = RED_LIGHT;
    light->duration = RED_LIGHT_DURATION;
    light->transition = false;
}

// Update the traffic light state
void update_traffic_light(TrafficLight* light) {
    if (light->transition) {
        light->duration--;
        if (light->duration == 0) {
            light->transition = false;
            switch (light->state) {
                case RED_LIGHT:
                    light->state = GREEN_LIGHT;
                    light->duration = GREEN_LIGHT_DURATION;
                    break;
                case YELLOW_LIGHT:
                    light->state = RED_LIGHT;
                    light->duration = RED_LIGHT_DURATION;
                    break;
                case GREEN_LIGHT:
                    light->state = YELLOW_LIGHT;
                    light->duration = YELLOW_LIGHT_DURATION;
                    break;
            }
        }
    }
}

// Print the current state of the traffic light
void print_traffic_light(TrafficLight* light) {
    switch (light->state) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
    }
}

// Start the traffic light controller
void traffic_light_controller(TrafficLight* light) {
    srand(time(NULL));
    init_traffic_light(light);
    while (true) {
        print_traffic_light(light);
        update_traffic_light(light);
        usleep(1000000);
    }
}

int main() {
    TrafficLight light;
    traffic_light_controller(&light);
    return 0;
}