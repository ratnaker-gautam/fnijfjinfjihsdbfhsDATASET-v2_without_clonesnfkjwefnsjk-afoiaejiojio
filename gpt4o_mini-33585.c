//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

void displayTrafficLight(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("Traffic Light: RED\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW\n");
            break;
        case GREEN:
            printf("Traffic Light: GREEN\n");
            break;
    }
}

void waitForSeconds(int seconds) {
    sleep(seconds);
}

int main() {
    TrafficLightState currentState = RED;

    while (1) {
        switch (currentState) {
            case RED:
                displayTrafficLight(RED);
                waitForSeconds(RED_DURATION);
                currentState = GREEN;
                break;

            case YELLOW:
                displayTrafficLight(YELLOW);
                waitForSeconds(YELLOW_DURATION);
                currentState = RED;
                break;

            case GREEN:
                displayTrafficLight(GREEN);
                waitForSeconds(GREEN_DURATION);
                currentState = YELLOW;
                break;
        }
    }
    
    return 0; // This line is never reached
}