//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
    #include <stdlib.h>

    // Define the traffic light states
    enum TrafficLightState {
        RED,
        YELLOW,
        GREEN
    };

    // Define the traffic light controller
    struct TrafficLightController {
        enum TrafficLightState state;
        int currentTime;
        int cycleTime;
    };

    // Define the traffic light functions
    void initTrafficLight(struct TrafficLightController* controller) {
        controller->state = RED;
        controller->currentTime = 0;
        controller->cycleTime = 10; // 10 seconds
    }

    void updateTrafficLight(struct TrafficLightController* controller) {
        if (controller->currentTime >= controller->cycleTime) {
            switch (controller->state) {
                case RED:
                    controller->state = YELLOW;
                    controller->currentTime = 0;
                    break;
                case YELLOW:
                    controller->state = GREEN;
                    controller->currentTime = 0;
                    break;
                case GREEN:
                    controller->state = RED;
                    controller->currentTime = 0;
                    break;
            }
        }
    }

    void displayTrafficLight(struct TrafficLightController* controller) {
        printf("Traffic light is: ");
        switch (controller->state) {
            case RED:
                printf("RED");
                break;
            case YELLOW:
                printf("YELLOW");
                break;
            case GREEN:
                printf("GREEN");
                break;
        }
        printf("\n");
    }

    int main() {
        struct TrafficLightController controller;
        initTrafficLight(&controller);
        while (1) {
            updateTrafficLight(&controller);
            displayTrafficLight(&controller);
            sleep(1); // Sleep for 1 second
        }
        return 0;
    }