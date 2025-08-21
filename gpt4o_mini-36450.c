//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // For sleep()

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

void printTrafficLight(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("  [R]  \n");
            printf("  STOP  \n");
            printf("        \n");
            break;
        case YELLOW:
            printf("  [Y]  \n");
            printf(" READY  \n");
            printf("        \n");
            break;
        case GREEN:
            printf("  [G]  \n");
            printf("  GO!   \n");
            printf("        \n");
            break;
    }
}

void trafficLightController() {
    TrafficLightState state = RED;
    int cycleCount = 0;

    while (cycleCount < 10) {
        switch (state) {
            case RED:
                printTrafficLight(RED);
                sleep(5);  // Red for 5 seconds
                state = GREEN;
                break;
            case GREEN:
                printTrafficLight(GREEN);
                sleep(5);  // Green for 5 seconds
                state = YELLOW;
                break;
            case YELLOW:
                printTrafficLight(YELLOW);
                sleep(2);  // Yellow for 2 seconds
                state = RED;
                break;
        }
        cycleCount++;
        printf("\n");  // New line for better readability
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Cycle Count: 10 cycles\n\n");
    trafficLightController();
    printf("Simulation ended.\n");

    return 0;
}