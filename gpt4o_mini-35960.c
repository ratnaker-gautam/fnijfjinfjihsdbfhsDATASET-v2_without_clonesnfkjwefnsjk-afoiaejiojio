//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 10

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    time_t start_time;
} TrafficLight;

void initializeTrafficLight(TrafficLight* light) {
    light->state = RED;
    light->start_time = time(NULL);
}

void updateTrafficLight(TrafficLight* light) {
    time_t current_time = time(NULL);
    int elapsed_time = difftime(current_time, light->start_time);

    switch (light->state) {
        case RED:
            if (elapsed_time >= RED_DURATION) {
                light->state = GREEN;
                light->start_time = current_time;
            }
            break;

        case GREEN:
            if (elapsed_time >= GREEN_DURATION) {
                light->state = YELLOW;
                light->start_time = current_time;
            }
            break;

        case YELLOW:
            if (elapsed_time >= YELLOW_DURATION) {
                light->state = RED;
                light->start_time = current_time;
            }
            break;
    }
}

void printTrafficLightState(const TrafficLight* light) {
    switch (light->state) {
        case RED:
            printf("Traffic Light is RED\n");
            break;
        case YELLOW:
            printf("Traffic Light is YELLOW\n");
            break;
        case GREEN:
            printf("Traffic Light is GREEN\n");
            break;
    }
}

int main() {
    TrafficLight trafficLight;
    initializeTrafficLight(&trafficLight);
    
    printf("Traffic Light Control Simulation:\n");
    printf("Press Ctrl+C to stop the simulation.\n");

    while (1) {
        updateTrafficLight(&trafficLight);
        printTrafficLightState(&trafficLight);
        sleep(1);
    }

    return 0;
}