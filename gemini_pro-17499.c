//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define RED_LIGHT_TIME 10
#define GREEN_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 5

enum TrafficLightState {
    RED_LIGHT,
    GREEN_LIGHT,
    YELLOW_LIGHT
};

void printTrafficLightState(enum TrafficLightState state) {
    switch (state) {
        case RED_LIGHT:
            printf("RED LIGHT ON! STOP!\n");
            break;
        case GREEN_LIGHT:
            printf("GREEN LIGHT ON! GO!\n");
            break;
        case YELLOW_LIGHT:
            printf("YELLOW LIGHT ON! SLOW DOWN!\n");
            break;
    }
}

int main() {
    enum TrafficLightState state = RED_LIGHT;
    int timeElapsed = 0;

    while (true) {
        // Print the current traffic light state
        printTrafficLightState(state);

        // Increment the time elapsed
        timeElapsed++;

        // Check if it's time to change the traffic light state
        switch (state) {
            case RED_LIGHT:
                if (timeElapsed >= RED_LIGHT_TIME) {
                    state = GREEN_LIGHT;
                    timeElapsed = 0;
                }
                break;
            case GREEN_LIGHT:
                if (timeElapsed >= GREEN_LIGHT_TIME) {
                    state = YELLOW_LIGHT;
                    timeElapsed = 0;
                }
                break;
            case YELLOW_LIGHT:
                if (timeElapsed >= YELLOW_LIGHT_TIME) {
                    state = RED_LIGHT;
                    timeElapsed = 0;
                }
                break;
        }
    }

    return 0;
}