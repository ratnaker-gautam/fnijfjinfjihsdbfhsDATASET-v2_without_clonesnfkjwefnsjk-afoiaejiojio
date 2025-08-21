//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
// Hark! A C Traffic Light Controller, in the Tongue of Minstrels and Scribes

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
enum LightState {
    LIGHT_RED,
    LIGHT_YELLOW,
    LIGHT_GREEN
};

// Define the duration of each state
int redDuration = 10;
int yellowDuration = 5;
int greenDuration = 15;

// Define the current state of the traffic light
enum LightState currentState = LIGHT_RED;

// Function to simulate the traffic light controller
void trafficLightController() {
    // Loop forever
    while (1) {
        // Check the current state of the traffic light
        switch (currentState) {
        case LIGHT_RED:
            // The traffic light is red, so wait for the red duration
            sleep(redDuration);
            // Transition to the yellow state
            currentState = LIGHT_YELLOW;
            break;

        case LIGHT_YELLOW:
            // The traffic light is yellow, so wait for the yellow duration
            sleep(yellowDuration);
            // Transition to the green state
            currentState = LIGHT_GREEN;
            break;

        case LIGHT_GREEN:
            // The traffic light is green, so wait for the green duration
            sleep(greenDuration);
            // Transition to the red state
            currentState = LIGHT_RED;
            break;
        }
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Start the traffic light controller
    trafficLightController();

    return 0;
}