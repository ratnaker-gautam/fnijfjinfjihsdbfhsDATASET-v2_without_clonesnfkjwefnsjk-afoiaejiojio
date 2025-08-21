//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 2
#define GREEN_LIGHT_DURATION 5

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

TrafficLightState currentLight = RED;

void displayLightStatus(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\rTraffic Light: RED! Stop!   ");
            break;
        case YELLOW:
            printf("\rTraffic Light: YELLOW! Caution! ");
            break;
        case GREEN:
            printf("\rTraffic Light: GREEN! Go!      ");
            break;
        default:
            printf("\rTraffic Light: ERROR!         ");
            break;
    }
    fflush(stdout);
}

void changeTrafficLight() {
    while (1) {
        switch (currentLight) {
            case RED:
                displayLightStatus(RED);
                sleep(RED_LIGHT_DURATION);
                currentLight = GREEN;
                break;

            case GREEN:
                displayLightStatus(GREEN);
                sleep(GREEN_LIGHT_DURATION);
                currentLight = YELLOW;
                break;

            case YELLOW:
                displayLightStatus(YELLOW);
                sleep(YELLOW_LIGHT_DURATION);
                currentLight = RED;
                break;

            default:
                break;
        }
    }
}

void handleExit(int signal) {
    printf("\nExiting Traffic Light Controller...\n");
    exit(0);
}

int main() {
    signal(SIGINT, handleExit);
    
    printf("Traffic Light Controller Started...\n");
    printf("Press Ctrl+C to stop.\n");

    changeTrafficLight();

    return 0;
}