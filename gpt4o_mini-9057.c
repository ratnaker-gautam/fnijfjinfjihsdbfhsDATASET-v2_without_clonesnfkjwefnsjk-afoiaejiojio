//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Traffic light colors
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightColor;

// Structure representing a traffic light
typedef struct {
    TrafficLightColor color;
    int duration; // duration in seconds
} TrafficLight;

// Function to change the color of the traffic light
void changeColor(TrafficLight *light, TrafficLightColor newColor) {
    light->color = newColor;
}

// Function to display the current state of the traffic light
void displayLightState(const TrafficLight *light) {
    switch (light->color) {
        case RED:
            printf("[RED] - Stop!\n");
            break;
        case GREEN:
            printf("[GREEN] - Go!\n");
            break;
        case YELLOW:
            printf("[YELLOW] - Caution!\n");
            break;
        default:
            break;
    }
}

// Function to simulate traffic light operation
void operateTrafficLight(TrafficLight *light) {
    while (1) {
        // Green light phase
        changeColor(light, GREEN);
        displayLightState(light);
        sleep(light->duration); // keep green for the specified duration

        // Yellow light phase
        changeColor(light, YELLOW);
        displayLightState(light);
        sleep(light->duration); // keep yellow for the specified duration

        // Red light phase
        changeColor(light, RED);
        displayLightState(light);
        sleep(light->duration); // keep red for the specified duration
    }
}

// Signal handler for graceful termination
void handleSignal(int signal) {
    printf("\nTerminating traffic light simulation. Farewell!\n");
    exit(0);
}

// Main function
int main() {
    // Register signal handler for graceful exit
    signal(SIGINT, handleSignal);

    // Define durations in seconds
    int greenDuration = 10;
    int yellowDuration = 3;
    int redDuration = 10;

    // Create a traffic light instance
    TrafficLight trafficLight = {.color = RED, .duration = 0};

    // Set the durations for each color phase
    trafficLight.duration = greenDuration; // set duration according to the current phase

    printf("Sherlock Holmes is crossing the bustling streets of London.\n");
    printf("Behold! The traffic light system is now under observation!\n");

    // Start the traffic light operation
    operateTrafficLight(&trafficLight);

    return 0;
}