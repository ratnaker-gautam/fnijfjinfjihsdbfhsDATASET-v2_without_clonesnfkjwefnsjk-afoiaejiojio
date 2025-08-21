//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_DURATION 5
#define GREEN_DURATION 5
#define YELLOW_DURATION 2

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

TrafficLightState currentState = RED;
bool running = true;

void signal_handler(int signal) {
    running = false;
}

void displayLight(TrafficLightState state) {
    switch(state) {
        case RED:
            printf("\rTraffic Light: RED   \n");
            break;
        case GREEN:
            printf("\rTraffic Light: GREEN \n");
            break;
        case YELLOW:
            printf("\rTraffic Light: YELLOW\n");
            break;
    }
    fflush(stdout);
}

void transitionTrafficLight() {
    while (running) {
        displayLight(currentState);
        
        switch (currentState) {
            case RED:
                sleep(RED_DURATION);
                currentState = GREEN;
                break;
            case GREEN:
                sleep(GREEN_DURATION);
                currentState = YELLOW;
                break;
            case YELLOW:
                sleep(YELLOW_DURATION);
                currentState = RED;
                break;
        }
    }
}

int main() {
    // Setting up signal handling to gracefully stop the program
    signal(SIGINT, signal_handler);
    
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n");

    // Start the traffic light control
    transitionTrafficLight();

    // Final status display
    printf("\nTraffic light simulation stopped.\n");
    return 0;
}