//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the traffic light states
enum TrafficLightState {
    RED,
    GREEN,
    YELLOW
};

// Define the traffic light controller structure
struct TrafficLightController {
    int state;
    int cycleTime;
    int currentTime;
};

// Define the traffic light controller functions
void trafficLightControllerInit(struct TrafficLightController *controller) {
    controller->state = RED;
    controller->cycleTime = 10;
    controller->currentTime = 0;
}

void trafficLightControllerUpdate(struct TrafficLightController *controller) {
    // Update the current time
    controller->currentTime += 1;

    // Check if the cycle time has been reached
    if (controller->currentTime >= controller->cycleTime) {
        // Change the traffic light state
        switch (controller->state) {
            case RED:
                controller->state = GREEN;
                break;
            case GREEN:
                controller->state = YELLOW;
                break;
            case YELLOW:
                controller->state = RED;
                break;
        }

        // Reset the current time
        controller->currentTime = 0;
    }
}

// Define the main function
int main() {
    // Initialize the traffic light controller
    struct TrafficLightController controller;
    trafficLightControllerInit(&controller);

    // Run the traffic light controller for 10 seconds
    int i;
    for (i = 0; i < 100; i++) {
        // Update the traffic light controller
        trafficLightControllerUpdate(&controller);

        // Print the traffic light state
        switch (controller.state) {
            case RED:
                printf("Red\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
        }
    }

    return 0;
}