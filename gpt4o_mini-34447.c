//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

TrafficLightState currentLight;
int greenTime = 10;  // Duration for green light in seconds
int yellowTime = 3;  // Duration for yellow light in seconds
int redTime = 10;     // Duration for red light in seconds

void changeLight(TrafficLightState newState) {
    currentLight = newState;
    switch (currentLight) {
        case RED:
            printf("\nCurrent Light: RED\n");
            break;
        case GREEN:
            printf("\nCurrent Light: GREEN\n");
            break;
        case YELLOW:
            printf("\nCurrent Light: YELLOW\n");
            break;
    }
}

void trafficLightController() {
    while (1) {
        changeLight(GREEN);
        sleep(greenTime);
        
        changeLight(YELLOW);
        sleep(yellowTime);
        
        changeLight(RED);
        sleep(redTime);
    }
}

void signalHandler(int sig) {
    if (sig == SIGINT) {
        printf("\nTraffic Light Controller shutting down...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signalHandler);
    currentLight = RED;  // Initial state of the traffic light
    printf("Traffic Light Controller Running...\n");
    printf("Press Ctrl+C to stop the simulation.\n");

    // Start the traffic light controller
    trafficLightController();

    return 0;
}