//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4

// Traffic light states
enum traffic_light_state {
    RED_STATE = 0,
    YELLOW_STATE = 1,
    GREEN_STATE = 2,
    PEDESTRIAN_STATE = 3
};

// Traffic light data structure
typedef struct {
    enum traffic_light_state state;
    int duration;
    int current_time;
} TrafficLight;

// Initialize traffic lights with default durations
void init_traffic_lights(TrafficLight* lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].state = RED_STATE;
        lights[i].duration = 30; // in seconds
        lights[i].current_time = 0;
    }
}

// Update traffic light state based on current time
void update_traffic_light(TrafficLight* light) {
    light->current_time++;

    if (light->current_time >= light->duration) {
        light->current_time = 0;

        switch (light->state) {
            case RED_STATE:
                light->state = GREEN_STATE;
                break;
            case YELLOW_STATE:
                light->state = RED_STATE;
                break;
            case GREEN_STATE:
                light->state = YELLOW_STATE;
                break;
            case PEDESTRIAN_STATE:
                light->state = RED_STATE;
                break;
        }
    }
}

// Print current state of all traffic lights
void print_traffic_lights(TrafficLight* lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d: ", i + 1);

        switch (lights[i].state) {
            case RED_STATE:
                printf("red\n");
                break;
            case YELLOW_STATE:
                printf("yellow\n");
                break;
            case GREEN_STATE:
                printf("green\n");
                break;
            case PEDESTRIAN_STATE:
                printf("pedestrian\n");
                break;
        }
    }
}

int main() {
    TrafficLight lights[NUM_LIGHTS];
    init_traffic_lights(lights);

    while (1) {
        system("clear");
        print_traffic_lights(lights);
        sleep(1);

        for (int i = 0; i < NUM_LIGHTS; i++) {
            update_traffic_light(&lights[i]);
        }
    }

    return 0;
}