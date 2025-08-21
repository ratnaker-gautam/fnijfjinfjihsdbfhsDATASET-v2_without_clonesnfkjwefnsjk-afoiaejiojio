//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <stdbool.h>

#define RED_DURATION 5
#define GREEN_DURATION 5
#define YELLOW_DURATION 2

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

typedef struct {
    TrafficLightState currentState;
    bool running;
} TrafficLight;

TrafficLight trafficLight;

void *trafficLightController(void *arg) {
    while (trafficLight.running) {
        switch (trafficLight.currentState) {
            case RED:
                printf("Traffic Light: RED\n");
                sleep(RED_DURATION);
                trafficLight.currentState = GREEN;
                break;
            case GREEN:
                printf("Traffic Light: GREEN\n");
                sleep(GREEN_DURATION);
                trafficLight.currentState = YELLOW;
                break;
            case YELLOW:
                printf("Traffic Light: YELLOW\n");
                sleep(YELLOW_DURATION);
                trafficLight.currentState = RED;
                break;
        }
    }
    return NULL;
}

void signalHandler(int signal) {
    if (signal == SIGINT) {
        printf("\nStopping traffic light controller...\n");
        trafficLight.running = false;
    }
}

void setupSignalHandler() {
    struct sigaction sa;
    sa.sa_handler = signalHandler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
}

int main() {
    pthread_t controllerThread;

    trafficLight.currentState = RED;
    trafficLight.running = true;

    setupSignalHandler();

    printf("Starting traffic light controller...\n");

    if (pthread_create(&controllerThread, NULL, trafficLightController, NULL)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    // Main thread simulates something useful while the traffic light is operating
    while (trafficLight.running) {
        printf("Main thread is operating...\n");
        // Doing some main thread work; can be replaced by actual functionality
        sleep(1);
    }

    pthread_join(controllerThread, NULL);
    printf("Traffic light controller has stopped safely.\n");

    return 0;
}