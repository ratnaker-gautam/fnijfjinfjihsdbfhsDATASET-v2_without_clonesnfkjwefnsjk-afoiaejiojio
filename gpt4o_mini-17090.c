//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_TIME 5
#define YELLOW_TIME 2
#define GREEN_TIME 5

typedef enum { RED, YELLOW, GREEN } TrafficLightState;

TrafficLightState currentLight = RED;
bool running = true;

void signal_handler(int signum) {
    if (signum == SIGINT) {
        running = false;
    }
}

void displayLight(TrafficLightState light) {
    switch (light) {
        case RED:
            printf("\rTraffic Light: RED  \n");
            break;
        case YELLOW:
            printf("\rTraffic Light: YELLOW\n");
            break;
        case GREEN:
            printf("\rTraffic Light: GREEN \n");
            break;
    }
    fflush(stdout);
}

void changeLight() {
    switch (currentLight) {
        case RED:
            currentLight = GREEN;
            sleep(RED_TIME);
            break;
        case GREEN:
            currentLight = YELLOW;
            sleep(GREEN_TIME);
            break;
        case YELLOW:
            currentLight = RED;
            sleep(YELLOW_TIME);
            break;
    }
}

int main() {
    signal(SIGINT, signal_handler);
    printf("Traffic Light Controller\n");
    
    while (running) {
        displayLight(currentLight);
        changeLight();
    }

    printf("\nTraffic Light Controller stopped.\n");
    return 0;
}