//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

typedef struct {
    TrafficLightState state;
    void (*changeState)(struct TrafficLightController*);
} TrafficLightController;

void displayState(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\n\t\t\t🟥 RED LIGHT - Stop! 🟥\n");
            break;
        case GREEN:
            printf("\n\t\t\t🟩 GREEN LIGHT - Go! 🟩\n");
            break;
        case YELLOW:
            printf("\n\t\t\t🟨 YELLOW LIGHT - Caution! 🟨\n");
            break;
    }
    fflush(stdout);
}

void switchToGreen(TrafficLightController *controller) {
    controller->state = GREEN;
    displayState(controller->state);
    sleep(5); // Green light duration
    controller->changeState(controller);
}

void switchToYellow(TrafficLightController *controller) {
    controller->state = YELLOW;
    displayState(controller->state);
    sleep(2); // Yellow light duration
    controller->changeState(controller);
}

void switchToRed(TrafficLightController *controller) {
    controller->state = RED;
    displayState(controller->state);
    sleep(5); // Red light duration
    controller->changeState(controller);
}

void changeState(TrafficLightController *controller) {
    switch (controller->state) {
        case RED:
            switchToGreen(controller);
            break;
        case GREEN:
            switchToYellow(controller);
            break;
        case YELLOW:
            switchToRed(controller);
            break;
    }
}

void initializeTrafficLight(TrafficLightController *controller) {
    controller->state = RED; // Start with RED
    controller->changeState = changeState;
}

void signalHandler(int signum) {
    printf("\nTraffic light system shutting down...\n");
    exit(0);
}

int main() {
    TrafficLightController controller;
    signal(SIGINT, signalHandler); // Capture interrupt signal

    initializeTrafficLight(&controller);

    printf("Traffic Light Controller:\n");
    printf("----------------------------------\n");

    while (1) {
        controller.changeState(&controller);
    }

    return 0;
}