//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: beginner-friendly
#include <stdio.h>
#include <unistd.h>

typedef enum { RED, YELLOW, GREEN } TrafficLightState;

void displayTrafficLight(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\n===== Traffic Light =====\n");
            printf("        RED        \n");
            printf("                    \n");
            printf("======================\n");
            break;
        case YELLOW:
            printf("\n===== Traffic Light =====\n");
            printf("       YELLOW      \n");
            printf("                    \n");
            printf("======================\n");
            break;
        case GREEN:
            printf("\n===== Traffic Light =====\n");
            printf("       GREEN       \n");
            printf("                    \n");
            printf("======================\n");
            break;
    }
}

void trafficLightController() {
    TrafficLightState state = RED; // Initial state

    while (1) {
        switch (state) {
            case RED:
                displayTrafficLight(RED);
                sleep(10); // Red light for 10 seconds
                state = GREEN; // Change to green
                break;
            case GREEN:
                displayTrafficLight(GREEN);
                sleep(10); // Green light for 10 seconds
                state = YELLOW; // Change to yellow
                break;
            case YELLOW:
                displayTrafficLight(YELLOW);
                sleep(3); // Yellow light for 3 seconds
                state = RED; // Change back to red
                break;
        }
    }
}

int main() {
    printf("Welcome to the Traffic Light Simulation!\n");
    printf("Starting the traffic light controller...\n");
    trafficLightController();
    
    return 0; // This line will never be reached but is here for completeness.
}