//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // duration for which light stays in this state
} TrafficLight;

TrafficLight trafficLight;

void switchTrafficLight() {
    switch (trafficLight.state) {
        case RED:
            trafficLight.state = GREEN;
            trafficLight.duration = 5; // Green for 5 seconds
            break;
        case GREEN:
            trafficLight.state = YELLOW;
            trafficLight.duration = 2; // Yellow for 2 seconds
            break;
        case YELLOW:
            trafficLight.state = RED;
            trafficLight.duration = 5; // Red for 5 seconds
            break;
    }
}

char* getLightColor() {
    switch (trafficLight.state) {
        case RED:
            return "RED";
        case GREEN:
            return "GREEN";
        case YELLOW:
            return "YELLOW";
    }
    return "UNKNOWN";
}

void signalHandler(int signal_number) {
    if (signal_number == SIGINT) {
        printf("\nTraffic light controller shutting down.\n");
        exit(0);
    }
}

void displayTrafficLight() {
    while (true) {
        printf("Current Traffic Light: %s\n", getLightColor());
        sleep(trafficLight.duration);
        switchTrafficLight();
    }
}

void initializeTrafficLight() {
    trafficLight.state = RED;  // Initial state
    trafficLight.duration = 5; // Initial duration
}

int main() {
    // Set up signal handler for graceful exit on Ctrl+C
    signal(SIGINT, signalHandler);

    initializeTrafficLight();
    printf("Traffic Light Controller started.\n");
    
    // Start displaying traffic lights
    displayTrafficLight();

    return 0;
}