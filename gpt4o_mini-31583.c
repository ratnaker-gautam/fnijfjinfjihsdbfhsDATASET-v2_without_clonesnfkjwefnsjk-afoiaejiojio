//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GREEN_DURATION 5
#define YELLOW_DURATION 2
#define RED_DURATION 5

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

void displayTrafficLight(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\n   ***   \n");
            printf(" *     * \n");
            printf(" * RED * \n");
            printf(" *     * \n");
            printf("   ***   \n");
            break;
        case YELLOW:
            printf("\n   ***   \n");
            printf(" *     * \n");
            printf(" * YELLOW * \n");
            printf(" *     * \n");
            printf("   ***   \n");
            break;
        case GREEN:
            printf("\n   ***   \n");
            printf(" *     * \n");
            printf(" * GREEN * \n");
            printf(" *     * \n");
            printf("   ***   \n");
            break;
    }
}

void trafficLightCycle() {
    TrafficLightState state = RED;

    while (1) {
        switch (state) {
            case RED:
                displayTrafficLight(RED);
                sleep(RED_DURATION);
                state = GREEN;
                break;
            case GREEN:
                displayTrafficLight(GREEN);
                sleep(GREEN_DURATION);
                state = YELLOW;
                break;
            case YELLOW:
                displayTrafficLight(YELLOW);
                sleep(YELLOW_DURATION);
                state = RED;
                break;
        }
        fflush(stdout);
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Traffic light will change colors in a loop.\n");
    printf("Press Ctrl+C to stop the simulation.\n");

    trafficLightCycle();

    return 0;
}