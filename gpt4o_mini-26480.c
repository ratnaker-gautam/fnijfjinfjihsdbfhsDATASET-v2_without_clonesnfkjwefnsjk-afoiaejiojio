//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <unistd.h>  // For sleep function

// Define states for the traffic lights
enum TrafficLightState {
    RED,
    GREEN,
    YELLOW
};

// Function to print the current traffic light status and simulate traffic
void displayTrafficLight(enum TrafficLightState state) {
    // Clear the console for better visibility of changes
    printf("\033[H\033[J");

    // Print the traffic light based on the current state
    switch (state) {
        case RED:
            printf("  🟥  \n");
            printf("  STOP!  \n");
            printf("  🚦  \n");
            printf("  🚗  🚗  \n");
            break;
        
        case GREEN:
            printf("  🟩  \n");
            printf("  GO!  \n");
            printf("  🚦  \n");
            printf("  🏎️  🏎️  \n");
            printf("   🚗  🚗  🚗  \n");
            break;

        case YELLOW:
            printf("  🟡  \n");
            printf("  SLOW DOWN!  \n");
            printf("  🚦  \n");
            printf("  🚗  🚗  🚗  \n");
            break;
    }
}

int main() {
    enum TrafficLightState currentState = RED;
    // Duration of each state in seconds
    const int redDuration = 5;
    const int yellowDuration = 2;
    const int greenDuration = 5;

    while (1) {
        // Red Light
        displayTrafficLight(currentState);
        sleep(redDuration);
        currentState = GREEN; // Change to green
        
        // Green Light
        displayTrafficLight(currentState);
        sleep(greenDuration);
        currentState = YELLOW; // Change to yellow
        
        // Yellow Light
        displayTrafficLight(currentState);
        sleep(yellowDuration);
        currentState = RED; // Change back to red
    }

    return 0;
}