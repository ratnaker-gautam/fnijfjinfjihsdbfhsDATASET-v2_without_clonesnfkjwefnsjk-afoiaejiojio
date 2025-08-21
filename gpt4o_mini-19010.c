//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: complete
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
    int duration; // Duration for each light in seconds
} TrafficLight;

TrafficLight trafficLight;

bool running = true;

void sigint_handler(int sig) {
    running = false;
}

void initTrafficLight() {
    trafficLight.state = RED;
    trafficLight.duration = 5; // Default duration for RED
}

void displayLight(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\033[1;31mRED LIGHT ON\033[0m\n");
            break;
        case GREEN:
            printf("\033[1;32mGREEN LIGHT ON\033[0m\n");
            break;
        case YELLOW:
            printf("\033[1;33mYELLOW LIGHT ON\033[0m\n");
            break;
    }
}

void changeLight() {
    if (trafficLight.state == RED) {
        trafficLight.state = GREEN;
        trafficLight.duration = 5; // 5 seconds of GREEN
    } 
    else if (trafficLight.state == GREEN) {
        trafficLight.state = YELLOW;
        trafficLight.duration = 2; // 2 seconds of YELLOW
    } 
    else {
        trafficLight.state = RED;
        trafficLight.duration = 5; // 5 seconds of RED
    }
}

void runTrafficLightController() {
    while (running) {
        displayLight(trafficLight.state);
        sleep(trafficLight.duration);
        changeLight();
    }
}

void cleanup() {
    printf("\nTraffic Light Controller shutting down...\n");
}

int main() {
    signal(SIGINT, sigint_handler); 

    initTrafficLight();
    printf("Traffic Light Controller started. Press Ctrl+C to stop.\n");
    runTrafficLightController();
    
    cleanup();
    return 0;
}