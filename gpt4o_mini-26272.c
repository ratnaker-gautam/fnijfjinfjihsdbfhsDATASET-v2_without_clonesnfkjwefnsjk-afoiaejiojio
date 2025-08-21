//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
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
    int duration; // duration in seconds
} TrafficLight;

TrafficLight trafficLight;

void changeLight(TrafficLightState newState) {
    trafficLight.state = newState;
    switch (newState) {
        case RED:
            printf("Traffic Light: RED\n");
            break;
        case GREEN:
            printf("Traffic Light: GREEN\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW\n");
            break;
    }
}

void signalHandler(int signum) {
    printf("\nTraffic Light Controller stopped.\n");
    exit(0);
}

void initializeTrafficLight() {
    trafficLight.state = RED;
    trafficLight.duration = 0;
}

void runTrafficLightCycle() {
    while (true) {
        changeLight(RED);
        trafficLight.duration = 30; // RED for 30 seconds
        sleep(trafficLight.duration);

        changeLight(GREEN);
        trafficLight.duration = 30; // GREEN for 30 seconds
        sleep(trafficLight.duration);

        changeLight(YELLOW);
        trafficLight.duration = 5; // YELLOW for 5 seconds
        sleep(trafficLight.duration);
    }
}

int main() {
    signal(SIGINT, signalHandler); // Handle CTRL+C to stop the program

    initializeTrafficLight();
    printf("Traffic Light Controller started.\n");
    
    runTrafficLightCycle();

    return 0;
}