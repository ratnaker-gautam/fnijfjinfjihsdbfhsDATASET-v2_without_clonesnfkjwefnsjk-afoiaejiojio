//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define GREEN_TIME 10    // Duration for green light
#define YELLOW_TIME 3    // Duration for yellow light
#define RED_TIME 10      // Duration for red light
#define PEDESTRIAN_TIME 5 // Duration for pedestrian crossing

typedef enum {
    RED,
    GREEN,
    YELLOW
} LightState;

typedef struct {
    LightState carLight;
    bool pedestrianRequest;
} TrafficControlSystem;

TrafficControlSystem trafficSystem;

void initializeTrafficSystem() {
    trafficSystem.carLight = RED;
    trafficSystem.pedestrianRequest = false;
}

void changeLight(LightState newLight) {
    trafficSystem.carLight = newLight;
    switch (newLight) {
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

void handlePedestrianRequest() {
    if (!trafficSystem.pedestrianRequest) {
        printf("Pedestrian requesting to cross...\n");
        trafficSystem.pedestrianRequest = true;
    }
}

void trafficLightController() {
    while (1) {
        changeLight(GREEN);
        sleep(GREEN_TIME);
        
        changeLight(YELLOW);
        sleep(YELLOW_TIME);
        
        changeLight(RED);
        sleep(RED_TIME);
        
        if (trafficSystem.pedestrianRequest) {
            printf("Pedestrian crossing...\n");
            sleep(PEDESTRIAN_TIME);
            printf("Pedestrian crossing complete.\n");
            trafficSystem.pedestrianRequest = false;
        }
    }
}

void signalHandler(int signo) {
    if (signo == SIGINT) {
        printf("\nTraffic Light Controller shutting down.\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signalHandler);
    initializeTrafficSystem();
    
    printf("Traffic Light Controller Started...\n");
    
    // Simulate a pedestrian request after a few cycles
    for (int i = 0; i < 5; i++) {
        sleep(5); // Simulate time passes
        if (i == 2) { // On the third cycle, request for pedestrian
            handlePedestrianRequest();
        }
    }
    
    trafficLightController();
    
    return 0;
}