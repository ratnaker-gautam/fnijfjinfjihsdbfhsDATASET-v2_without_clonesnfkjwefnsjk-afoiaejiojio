//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TIME 60 // maximum time for each light

// structure to represent a traffic light
typedef struct {
    int state; // current state of the light
    int time; // time until the light changes
} TrafficLight;

// function to initialize a traffic light
void init_traffic_light(TrafficLight *light) {
    light->state = 0;
    light->time = 0;
}

// function to update the state of a traffic light
void update_traffic_light(TrafficLight *light) {
    light->time--;
    if (light->time <= 0) {
        light->state = (light->state + 1) % 4;
        light->time = MAX_TIME;
    }
}

// function to print the state of a traffic light
void print_traffic_light(TrafficLight *light) {
    switch (light->state) {
        case 0:
            printf("Red\n");
            break;
        case 1:
            printf("Yellow\n");
            break;
        case 2:
            printf("Green\n");
            break;
        case 3:
            printf("Red\n");
            break;
    }
}

int main() {
    TrafficLight light;
    init_traffic_light(&light);

    while (1) {
        update_traffic_light(&light);
        print_traffic_light(&light);
        sleep(1);
    }

    return 0;
}