//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    UNKNOWN
} TrafficLightState;

const char* stateToString(TrafficLightState state) {
    switch(state) {
        case RED: return "RED";
        case GREEN: return "GREEN";
        case YELLOW: return "YELLOW";
        default: return "UNKNOWN";
    }
}

void displayState(TrafficLightState state) {
    printf("\nCurrent Traffic Light State: %s\n", stateToString(state));
    fflush(stdout); // Ensure output is displayed immediately
}

TrafficLightState nextState(TrafficLightState current) {
    switch(current) {
        case RED: return GREEN;
        case GREEN: return YELLOW;
        case YELLOW: return RED;
        default: return UNKNOWN;
    }
}

void manageTrafficLight(int cycles) {
    TrafficLightState state = RED; // Starting with RED
    for (int i = 0; i < cycles; i++) {
        displayState(state);
        switch(state) {
            case RED:
                sleep(5); // Red light duration
                break;
            case GREEN:
                sleep(5); // Green light duration
                break;
            case YELLOW:
                sleep(2); // Yellow light duration
                break;
            default:
                break;
        }
        state = nextState(state);
    }
}

void displayInstructions() {
    printf("Welcome to the Traffic Light Controller!\n");
    printf("You will control the traffic light simulation.\n");
    printf("Press ENTER to cycle through the lights or 'q' to quit.\n");
    printf("Enjoy your control over the traffic lights!\n");
}

int main() {
    displayInstructions();

    int cycles = 0;
    char input;
    while (1) {
        input = getchar(); // Wait for user input
        if (input == 'q') {
            printf("\nExiting the Traffic Light Controller. Goodbye!\n");
            break;
        } else if (input == '\n') {
            cycles++;
            printf("\nStarting cycle %d...\n", cycles);
            manageTrafficLight(1); // Manage one cycle of lights
        } else {
            printf("\nInvalid input! Press ENTER to continue or 'q' to quit.\n");
        }
    }

    return 0;
}