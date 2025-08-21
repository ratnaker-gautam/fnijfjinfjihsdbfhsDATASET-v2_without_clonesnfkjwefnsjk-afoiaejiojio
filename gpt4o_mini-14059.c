//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // duration in seconds
} TrafficLight;

void changeLight(TrafficLight *light);
void displayLightState(TrafficLight *light);
void signalHandler(int signum);

bool running = true;

int main() {
    // Initialize the traffic light
    TrafficLight light;
    light.state = RED;
    light.duration = 10; // start with red light duration

    // Set up signal handler for graceful exit
    signal(SIGINT, signalHandler);

    printf("Traffic Light Controller Initialized.\n");
    while (running) {
        displayLightState(&light);

        // Run the current light state
        sleep(light.duration);
        changeLight(&light);
    }

    printf("\nTraffic Light Controller shutting down...\n");
    return 0;
}

void changeLight(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 10; // green for 10 seconds
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 3; // yellow for 3 seconds
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 10; // red for 10 seconds
            break;
        case OFF:
            // Do nothing, as OFF state doesn't change in this simple model
            break;
        default:
            light->state = OFF; // ensure we never hit an invalid state
            break;
    }
}

void displayLightState(TrafficLight *light) {
    switch(light->state) {
        case RED:
            printf("\rTraffic Light State: RED        \n");
            break;
        case GREEN:
            printf("\rTraffic Light State: GREEN      \n");
            break;
        case YELLOW:
            printf("\rTraffic Light State: YELLOW     \n");
            break;
        case OFF:
            printf("\rTraffic Light State: OFF        \n");
            break;
        default:
            printf("\rUnknown State                    \n");
            break;
    }
}

void signalHandler(int signum) {
    running = false; // Set running to false to exit the loop
}