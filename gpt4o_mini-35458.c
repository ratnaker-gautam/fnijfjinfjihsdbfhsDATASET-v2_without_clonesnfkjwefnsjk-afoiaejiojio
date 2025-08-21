//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function

void displayTrafficLight(int lightColor);
void handleTrafficLight(int lightColor, int step);
void changeLight(int lightColor);
void displayPedestrianSignal(int signalColor);
void handlePedestrianSignal(int signalColor, int step);

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation at any time.\n\n");

    // Start the traffic light and pedestrian signal sequence
    handleTrafficLight(0, 1); // Start with Red light
    return 0;
}

void handleTrafficLight(int lightColor, int step) {
    displayTrafficLight(lightColor);

    switch (lightColor) {
        case 0: // Red Light
            if (step < 5) {
                sleep(1); // Wait for 1 second
                handleTrafficLight(lightColor, step + 1);
            } else {
                changeLight(1); // Change to Green
            }
            break;
        case 1: // Green Light
            if (step < 5) {
                sleep(1); // Wait for 1 second
                handleTrafficLight(lightColor, step + 1);
            } else {
                changeLight(2); // Change to Yellow
            }
            break;
        case 2: // Yellow Light
            if (step < 3) {
                sleep(1); // Wait for 1 second
                handleTrafficLight(lightColor, step + 1);
            } else {
                changeLight(0); // Change to Red
            }
            break;
        default:
            break;
    }
}

void changeLight(int nextColor) {
    printf("\nChanging traffic light...\n");
    handleTrafficLight(nextColor, 1); // Start new light sequence
}

void displayTrafficLight(int lightColor) {
    system("clear"); // Clear screen
    if (lightColor == 0) {
        printf("Traffic Light\n");
        printf("  [RED]  \n");
        printf("  [ ]    \n");
        printf("  [ ]    \n");
    } else if (lightColor == 1) {
        printf("Traffic Light\n");
        printf("  [ ]    \n");
        printf("  [GREEN] \n");
        printf("  [ ]    \n");
    } else if (lightColor == 2) {
        printf("Traffic Light\n");
        printf("  [ ]    \n");
        printf("  [YELLOW]\n");
        printf("  [ ]    \n");
    }
}

void handlePedestrianSignal(int signalColor, int step) {
    displayPedestrianSignal(signalColor);

    switch (signalColor) {
        case 0: // Don’t Walk
            if (step < 5) {
                sleep(1); // Wait for 1 second
                handlePedestrianSignal(signalColor, step + 1);
            } else {
                changeLight(0); // Change to Walk signal
            }
            break;
        case 1: // Walk
            if (step < 5) {
                sleep(1); // Wait for 1 second
                handlePedestrianSignal(signalColor, step + 1);
            } else {
                changeLight(2); // Change to Don't Walk signal
            }
            break;
        default:
            break;
    }
}

void displayPedestrianSignal(int signalColor) {
    if (signalColor == 0) {
        printf("Pedestrian Signal: DON'T WALK\n");
    } else if (signalColor == 1) {
        printf("Pedestrian Signal: WALK\n");
    }
}