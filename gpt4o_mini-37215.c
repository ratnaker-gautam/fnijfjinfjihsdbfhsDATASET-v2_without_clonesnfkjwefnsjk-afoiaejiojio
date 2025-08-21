//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <unistd.h>

// Define traffic light colors
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightColor;

// Function to get the string representation of the color
const char* colorToString(TrafficLightColor color) {
    switch (color) {
        case RED: return "RED";
        case GREEN: return "GREEN";
        case YELLOW: return "YELLOW";
        default: return "UNKNOWN";
    }
}

// Function to simulate traffic light behavior
void runTrafficLight() {
    TrafficLightColor currentColor = RED;

    while (1) {
        switch (currentColor) {
            case RED:
                printf("🚦 The light is now %s! Stop and wait patiently! 🌟\n", colorToString(currentColor));
                sleep(5); // RED light duration
                currentColor = GREEN;
                break;

            case GREEN:
                printf("🚦 The light is now %s! Go ahead, you have the right of way! 🚀\n", colorToString(currentColor));
                sleep(5); // GREEN light duration
                currentColor = YELLOW;
                break;

            case YELLOW:
                printf("🚦 The light is now %s! Prepare to stop! 🙈🔄\n", colorToString(currentColor));
                sleep(2); // YELLOW light duration
                currentColor = RED;
                break;
        }
    }
}

// Main function
int main() {
    printf("Welcome to the Happy Traffic Light Controller! 🎉🚦\n");
    printf("Let's make sure everyone gets to where they need to go safely and joyfully! 😊\n\n");
    
    runTrafficLight(); // Start the traffic light simulation

    return 0; // Program should never reach here in a continuous loop
}