//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5
#define TOGGLE 1

// Enum to represent the state of the traffic light
typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

// Function prototypes
void changeTrafficLightState(TrafficLightState *state);
void signalHandler(int signal);
void displayTrafficLight(TrafficLightState state);
void delay(int seconds);

// Global variable to control the running state
volatile sig_atomic_t running = 1;

int main() {
    // Setting up signal handling for graceful shutdown
    signal(SIGINT, signalHandler);

    TrafficLightState trafficLight = RED;

    printf("Starting Traffic Light Controller...\n");

    while (running) {
        displayTrafficLight(trafficLight);

        switch (trafficLight) {
            case RED:
                delay(RED_DURATION);
                trafficLight = GREEN;
                break;

            case GREEN:
                delay(GREEN_DURATION);
                trafficLight = YELLOW;
                break;

            case YELLOW:
                delay(YELLOW_DURATION);
                trafficLight = RED;
                break;

            default:
                // This should never occur
                trafficLight = RED;
                break;
        }
    }

    printf("Traffic Light Controller shutting down...\n");
    return 0;
}

void changeTrafficLightState(TrafficLightState *state) {
    *state = (*state + 1) % 3; // Cycle through 0 to 2
}

void signalHandler(int signal) {
    if (signal == SIGINT) {
        running = 0; // Stop the loop
    }
}

void displayTrafficLight(TrafficLightState state) {
    system("clear"); // Clear the console for better visibility
    switch (state) {
        case RED:
            printf("################################################################\n");
            printf("#                     🚦 RED LIGHT ON!                        #\n");
            printf("################################################################\n");
            break;
        case YELLOW:
            printf("################################################################\n");
            printf("#                    🚦 YELLOW LIGHT ON!                      #\n");
            printf("################################################################\n");
            break;
        case GREEN:
            printf("################################################################\n");
            printf("#                     🚦 GREEN LIGHT ON!                       #\n");
            printf("################################################################\n");
            break;
    }
    fflush(stdout); // Ensure the output is printed immediately
}

void delay(int seconds) {
    for (int i = seconds; i > 0; i--) {
        printf("Remaining time: %d seconds\n", i);
        fflush(stdout);
        sleep(1); // Sleep for 1 second
    }
}