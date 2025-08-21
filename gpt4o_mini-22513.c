//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

enum TrafficLightState {
    RED,
    GREEN,
    YELLOW
};

void displayLight(enum TrafficLightState state) {
    system("clear"); // Clear the console

    switch (state) {
        case RED:
            printf("   *****   \n");
            printf("   *   *   \n");
            printf("   *   *   \n");
            printf("   *****   \n");
            printf("   STOP!   \n");
            break;
        case GREEN:
            printf("           \n");
            printf("   *****   \n");
            printf("   *   *   \n");
            printf("   *   *   \n");
            printf("   *****   \n");
            printf("   GO!     \n");
            break;
        case YELLOW:
            printf("           \n");
            printf("           \n");
            printf("   *****   \n");
            printf("   *   *   \n");
            printf("   *   *   \n");
            printf("   *****   \n");
            printf("   WAIT!   \n");
            break;
    }
}

void trafficLightController() {
    while (1) {
        displayLight(RED);
        sleep(5); // Red light for 5 seconds

        displayLight(GREEN);
        sleep(5); // Green light for 5 seconds

        displayLight(YELLOW);
        sleep(2); // Yellow light for 2 seconds
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n\n");
    trafficLightController();
    return 0;
}