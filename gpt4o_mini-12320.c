//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

void displayTrafficLight(TrafficLightState state) {
    system("clear");  // Clear the terminal for a fresh display
    switch(state) {
        case RED:
            printf("  _______  \n");
            printf(" /       \\ \n");
            printf("|   RED   | \n");
            printf(" \\_______/  \n");
            printf("   STOP!    \n");
            break;
        case GREEN:
            printf("  _______  \n");
            printf(" /       \\ \n");
            printf("|  GREEN  | \n");
            printf(" \\_______/  \n");
            printf("   GO!      \n");
            break;
        case YELLOW:
            printf("  _______  \n");
            printf(" /       \\ \n");
            printf("| YELLOW   | \n");
            printf(" \\_______/  \n");
            printf("   CAUTION! \n");
            break;
    }
}

void trafficLightController() {
    TrafficLightState currentState = RED;
    int cycleCount = 0;

    while (cycleCount < 10) {  // Run for a limited number of cycles
        switch(currentState) {
            case RED:
                displayTrafficLight(RED);
                sleep(5); // RED light lasts for 5 seconds
                currentState = GREEN;
                break;

            case GREEN:
                displayTrafficLight(GREEN);
                sleep(5); // GREEN light lasts for 5 seconds
                currentState = YELLOW;
                break;

            case YELLOW:
                displayTrafficLight(YELLOW);
                sleep(2); // YELLOW light lasts for 2 seconds
                currentState = RED;
                break;
        }
        cycleCount++;
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n");
    
    trafficLightController();

    printf("Traffic light cycle completed.\n");
    return 0;
}