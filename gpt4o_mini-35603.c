//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5
#define TOTAL_CYCLES 10

typedef enum {
    RED,
    YELLOW,
    GREEN,
    OFF
} TrafficLightState;

void displayLight(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\033[31m"); // Set text to red
            printf("Red Light\n");
            break;
        case YELLOW:
            printf("\033[33m"); // Set text to yellow
            printf("Yellow Light\n");
            break;
        case GREEN:
            printf("\033[32m"); // Set text to green
            printf("Green Light\n");
            break;
        case OFF:
            printf("\033[0m"); // Reset color
            printf("Traffic Light Off\n");
            break;
    }
    printf("\033[0m"); // Reset text color to default
}

void sleepFor(int seconds) {
    for (int i = seconds; i > 0; i--) {
        printf("Changing in %d seconds...\n", i);
        sleep(1);
    }
}

void trafficLightController() {
    for (int i = 0; i < TOTAL_CYCLES; i++) {
        printf("\n--- Cycle %d ---\n", i + 1);

        displayLight(RED);
        sleepFor(RED_DURATION);

        displayLight(YELLOW);
        sleepFor(YELLOW_DURATION);

        displayLight(GREEN);
        sleepFor(GREEN_DURATION);
        
        displayLight(OFF);
        sleepFor(1); // Off for a second before starting the next cycle
    }
}

int main() {
    printf("Welcome to the Traffic Light Controller!\n");
    printf("Animation will display cycles of traffic lights.\n");
    
    trafficLightController();

    printf("Traffic light simulation completed.\n");
    return 0;
}