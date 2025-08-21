//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

// Define traffic light states
typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

// Global variable for the current state
TrafficLightState currentLight = RED;

// Function to simulate the traffic light control
void* trafficLightControl(void* arg) {
    while (1) {
        switch (currentLight) {
            case RED:
                printf("\nTraffic Light: RED\n");
                sleep(RED_DURATION);
                currentLight = GREEN;
                break;
            case YELLOW:
                printf("\nTraffic Light: YELLOW\n");
                sleep(YELLOW_DURATION);
                currentLight = RED;
                break;
            case GREEN:
                printf("\nTraffic Light: GREEN\n");
                sleep(GREEN_DURATION);
                currentLight = YELLOW;
                break;
        }
    }
    return NULL;
}

// Function to handle graceful termination of the program
void signalHandler(int signal) {
    printf("\nTraffic light controller shutting down gracefully.\n");
    exit(0);
}

int main() {
    // Register signal handler for TERMINATE signal
    signal(SIGINT, signalHandler);

    // Create a thread to control the traffic light
    pthread_t trafficLightThread;
    if (pthread_create(&trafficLightThread, NULL, trafficLightControl, NULL) != 0) {
        printf("Failed to create traffic light control thread.\n");
        return 1;
    }

    // Main thread will wait for the traffic light thread to finish
    pthread_join(trafficLightThread, NULL);

    return 0;
}