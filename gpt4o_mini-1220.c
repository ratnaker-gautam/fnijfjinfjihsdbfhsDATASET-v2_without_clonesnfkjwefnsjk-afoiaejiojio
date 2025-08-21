//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <signal.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    PEDESTRIAN_WAIT
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    bool pedestrianWaiting;
} TrafficLight;

void changeState(TrafficLight* light);
void handlePedestrianRequest(TrafficLight* light);
void displayTrafficLightState(TrafficLight* light);
void setupSignalHandler();

volatile sig_atomic_t changeRequested = 0;

void sigintHandler(int sig) {
    changeRequested = 1;
}

void setupSignalHandler() {
    struct sigaction sa;
    sa.sa_handler = sigintHandler;
    sigaction(SIGINT, &sa, NULL);
}

int main() {
    setupSignalHandler();

    TrafficLight trafficLight;
    trafficLight.state = RED;
    trafficLight.pedestrianWaiting = false;

    while (!changeRequested) {
        displayTrafficLightState(&trafficLight);
        changeState(&trafficLight);
        usleep(1000000); // Sleep for 1 second
    }

    printf("Traffic Light Controller shutting down...\n");
    return 0;
}

void changeState(TrafficLight* light) {
    switch (light->state) {
        case RED:
            if (light->pedestrianWaiting) {
                printf("Pedestrians crossing!\n");
                sleep(5); // Allow pedestrians to cross
                light->pedestrianWaiting = false;
                light->state = GREEN;
            } else {
                light->state = GREEN;
            }
            break;

        case GREEN:
            printf("Traffic light is GREEN. Cars go!\n");
            sleep(5); // Green light for 5 seconds
            light->state = YELLOW;
            break;

        case YELLOW:
            printf("Traffic light is YELLOW. Prepare to stop!\n");
            sleep(2); // Yellow light for 2 seconds
            light->state = RED;
            break;

        case PEDESTRIAN_WAIT:
            // This state could be expanded for more handling
            break;

        default:
            light->state = RED; // fallback
            break;
    }
}

void handlePedestrianRequest(TrafficLight* light) {
    light->pedestrianWaiting = true;
    printf("Pedestrian button pressed. Waiting for light to change...\n");
}

void displayTrafficLightState(TrafficLight* light) {
    switch (light->state) {
        case RED:
            printf("Current State: RED\n");
            break;
        case GREEN:
            printf("Current State: GREEN\n");
            break;
        case YELLOW:
            printf("Current State: YELLOW\n");
            break;
        case PEDESTRIAN_WAIT:
            printf("Current State: PEDESTRIAN WAIT\n");
            break;
    }
    
    // Simulate a pedestrian request (for testing purposes)
    if (rand() % 10 < 3) { // Randomly simulate a button press
        handlePedestrianRequest(light);
    }
}