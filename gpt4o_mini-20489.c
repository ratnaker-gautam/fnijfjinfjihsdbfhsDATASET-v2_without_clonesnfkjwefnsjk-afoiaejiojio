//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep()

// Define traffic light states
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

// Function prototypes
void displayLight(TrafficLightState state);
void runTrafficLightController();

int main() {
    printf("Traffic Light Controller Simulation\n");
    runTrafficLightController();
    return 0;
}

// Function to display the current light state
void displayLight(TrafficLightState state) {
    system("clear"); // Clear the console for better visualization
    switch (state) {
        case RED:
            printf("       [RED]       \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("---------------------\n");
            printf("       [GREEN]      \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("---------------------\n");
            printf("     [YELLOW]      \n");
            printf("         ||         \n");
            break;
        case GREEN:
            printf("       [RED]       \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("---------------------\n");
            printf("       [GREEN]      \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("---------------------\n");
            printf("     [YELLOW]      \n");
            printf("         ||         \n");
            break;
        case YELLOW:
            printf("       [RED]       \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("---------------------\n");
            printf("       [GREEN]      \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("         ||         \n");
            printf("---------------------\n");
            printf("     [YELLOW]      \n");
            printf("         ||         \n");
            break;
    }
}

// Function that runs the traffic light controller
void runTrafficLightController() {
    TrafficLightState lightState = RED;

    while (1) {
        // RED light state
        lightState = RED;
        displayLight(lightState);
        sleep(5); // RED light for 5 seconds

        // GREEN light state
        lightState = GREEN;
        displayLight(lightState);
        sleep(5); // GREEN light for 5 seconds

        // YELLOW light state
        lightState = YELLOW;
        displayLight(lightState);
        sleep(2); // YELLOW light for 2 seconds
    }
}