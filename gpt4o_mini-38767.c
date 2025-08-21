//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} LightState;

// Function prototypes
void changeLightState(LightState *state);
void signalHandler(int signal);
void printState(LightState state);

LightState currentState = OFF;
int running = 1;

int main() {
    signal(SIGINT, signalHandler); // Catch Ctrl+C to terminate gracefully

    while (running) {
        changeLightState(&currentState);
        printState(currentState);
        sleep(1); // Simulate 1 second delay for light change
    }

    printf("Traffic Light Controller has stopped.\n");
    return 0;
}

// Function to change the light state
void changeLightState(LightState *state) {
    switch (*state) {
        case OFF:
            *state = RED; // Turn on the light to RED
            break;
        case RED:
            *state = GREEN; // Change from RED to GREEN
            break;
        case GREEN:
            *state = YELLOW; // Change from GREEN to YELLOW
            break;
        case YELLOW:
            *state = RED; // Change from YELLOW back to RED
            break;
    }
}

// Function to print the current state of the light
void printState(LightState state) {
    switch (state) {
        case OFF:
            printf("Traffic Light: OFF\n");
            break;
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

// Signal handler to catch CTRL+C
void signalHandler(int signal) {
    if (signal == SIGINT) {
        running = 0; // Stop the loop
    }
}