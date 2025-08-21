//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

void displayTrafficLight(TrafficLightState state) {
    system("clear");  // Clear the console for a fresh display
    printf("*******************************\n");
    printf("*        Traffic Light         *\n");
    printf("*******************************\n\n");

    switch (state) {
        case RED:
            printf("          [RED]         \n");
            printf("          ######        \n");
            printf("          ######        \n");
            printf("    Stop! Vehicles must halt!\n");
            break;
        case GREEN:
            printf("         [GREEN]        \n");
            printf("          ######        \n");
            printf("          ######        \n");
            printf("    Go! It's safe to proceed!\n");
            break;
        case YELLOW:
            printf("        [YELLOW]       \n");
            printf("          ######        \n");
            printf("          ######        \n");
            printf("    Caution! Prepare to stop!\n");
            break;
    }

    printf("\n*******************************\n");
}

int main() {
    TrafficLightState currentState = RED;
    int duration = 0;

    while (1) {
        switch (currentState) {
            case RED:
                duration = 5;  // Red lasts longer
                displayTrafficLight(RED);
                break;
            case GREEN:
                duration = 3;  // Green is short
                displayTrafficLight(GREEN);
                break;
            case YELLOW:
                duration = 2;  // Yellow is quick
                displayTrafficLight(YELLOW);
                break;
        }

        sleep(duration); // Pause for the duration of the current light
        currentState = (currentState + 1) % 3; // Move to next state
    }

    return 0; // Program never reaches here due to infinite loop
}