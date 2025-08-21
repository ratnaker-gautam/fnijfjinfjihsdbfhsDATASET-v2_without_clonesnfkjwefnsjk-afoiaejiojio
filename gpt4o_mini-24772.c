//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep
#include <stdbool.h>

const int GREEN_DURATION = 5;    // Duration for Green light in seconds
const int YELLOW_DURATION = 2;   // Duration for Yellow light in seconds
const int RED_DURATION = 5;      // Duration for Red light in seconds
const int PEDESTRIAN_WAIT = 15;  // How long pedestrian waits

typedef enum {
    GREEN_LIGHT,
    YELLOW_LIGHT,
    RED_LIGHT,
    PEDESTRIAN_CROSS
} TrafficLightState;

void displayTrafficLight(TrafficLightState state) {
    switch (state) {
        case GREEN_LIGHT:
            printf("\nTraffic Light: GREEN!\n");
            printf("🚦 Go! It's your turn!\n");
            break;
        case YELLOW_LIGHT:
            printf("\nTraffic Light: YELLOW!\n");
            printf("⚠️ Caution! Prepare to stop!\n");
            break;
        case RED_LIGHT:
            printf("\nTraffic Light: RED!\n");
            printf("🛑 Stop! Wait for your turn!\n");
            break;
        case PEDESTRIAN_CROSS:
            printf("\nPedestrian Crossing! 🚶‍♂️\n");
            printf("Please wait %d seconds before crossing\n", PEDESTRIAN_WAIT);
            break;
    }
}

void trafficLightController() {
    TrafficLightState currentState = GREEN_LIGHT;

    while (true) {
        switch (currentState) {
            case GREEN_LIGHT:
                displayTrafficLight(currentState);
                sleep(GREEN_DURATION);
                currentState = YELLOW_LIGHT;
                break;

            case YELLOW_LIGHT:
                displayTrafficLight(currentState);
                sleep(YELLOW_DURATION);
                currentState = RED_LIGHT;
                break;

            case RED_LIGHT:
                displayTrafficLight(currentState);
                sleep(RED_DURATION);
                currentState = PEDESTRIAN_CROSS;
                break;

            case PEDESTRIAN_CROSS:
                displayTrafficLight(currentState);
                for (int count = PEDESTRIAN_WAIT; count > 0; --count) {
                    printf("  %d seconds left for crossing...\r", count);
                    fflush(stdout);
                    sleep(1);
                }
                printf("\n\nPedestrian can now cross safely!\n");
                currentState = GREEN_LIGHT;
                break;
        }
    }
}

int main() {
    printf("🚦 Welcome to the Traffic Light Simulator! 🚦\n");
    trafficLightController();
    return 0;
}