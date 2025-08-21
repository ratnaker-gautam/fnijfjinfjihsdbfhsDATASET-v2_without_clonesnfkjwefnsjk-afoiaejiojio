//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} LightState;

typedef struct {
    LightState vehicleLight;
    LightState pedestrianLight;
    int vehicleTimer;
    int pedestrianTimer;
} TrafficLight;

TrafficLight traffic;

void initializeTrafficLights() {
    traffic.vehicleLight = RED;
    traffic.pedestrianLight = GREEN;
    traffic.vehicleTimer = 60; // seconds
    traffic.pedestrianTimer = 10; // seconds
}

void toggleTrafficLights() {
    switch (traffic.vehicleLight) {
        case RED:
            traffic.vehicleLight = GREEN;
            traffic.pedestrianLight = RED;
            traffic.vehicleTimer = 60; // Vehicles go for 60 seconds
            traffic.pedestrianTimer = 10; // Pedestrians have 10 seconds
            break;
        case GREEN:
            traffic.vehicleLight = YELLOW;
            traffic.vehicleTimer = 5; // Vehicles prepare to stop for 5 seconds
            break;
        case YELLOW:
            traffic.vehicleLight = RED;
            traffic.pedestrianLight = GREEN;
            traffic.vehicleTimer = 60; // Prepare for next cycle
            traffic.pedestrianTimer = 10; // Pedestrians have 10 seconds
            break;
    }
}

void displayLights() {
    printf("Vehicle Light: ");
    switch (traffic.vehicleLight) {
        case RED:
            printf("RED ");
            break;
        case GREEN:
            printf("GREEN ");
            break;
        case YELLOW:
            printf("YELLOW ");
            break;
    }

    printf(" | Pedestrian Light: ");
    switch (traffic.pedestrianLight) {
        case RED:
            printf("RED\n");
            break;
        case GREEN:
            printf("GREEN\n");
            break;
        case YELLOW:
            printf("YELLOW\n");
            break;
    }
}

void signalHandler(int sig) {
    printf("\nTraffic Light Controller Stopped!\n");
    exit(0);
}

int main() {
    signal(SIGINT, signalHandler);
    initializeTrafficLights();

    while (true) {
        displayLights();
        
        if (traffic.vehicleLight == GREEN) {
            sleep(traffic.vehicleTimer);
            toggleTrafficLights();
        } else if (traffic.vehicleLight == YELLOW) {
            sleep(traffic.vehicleTimer);
            toggleTrafficLights();
        } else if (traffic.vehicleLight == RED) {
            sleep(traffic.pedestrianTimer);
            toggleTrafficLights();
        }
    }

    return 0;
}