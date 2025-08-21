//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} TrafficLightState;

void displayLight(TrafficLightState state) {
    switch(state) {
        case RED:
            printf("         _____   \n");
            printf("        |     |  \n");
            printf("        |  R  |  \n");
            printf("        |_____|  \n");
            printf("        |     |  \n");
            printf("        |     |  \n");
            printf("        |_____|  \n");
            break;
        case GREEN:
            printf("         _____   \n");
            printf("        |     |  \n");
            printf("        |  G  |  \n");
            printf("        |_____|  \n");
            printf("        |     |  \n");
            printf("        |     |  \n");
            printf("        |_____|  \n");
            break;
        case YELLOW:
            printf("         _____   \n");
            printf("        |     |  \n");
            printf("        |  Y  |  \n");
            printf("        |_____|  \n");
            printf("        |     |  \n");
            printf("        |     |  \n");
            printf("        |_____|  \n");
            break;
        case OFF:
            printf("         _____   \n");
            printf("        |     |  \n");
            printf("        |  O  |  \n");
            printf("        |_____|  \n");
            printf("        |     |  \n");
            printf("        |     |  \n");
            printf("        |_____|  \n");
            break;
    }
}

void runTrafficLight(int redDuration, int greenDuration, int yellowDuration) {
    while (true) {
        printf("\033[H\033[J"); // Clear screen
        displayLight(RED);
        printf("RED LIGHT - %d seconds\n", redDuration);
        sleep(redDuration);
        
        printf("\033[H\033[J"); 
        displayLight(GREEN);
        printf("GREEN LIGHT - %d seconds\n", greenDuration);
        sleep(greenDuration);
        
        printf("\033[H\033[J"); 
        displayLight(YELLOW);
        printf("YELLOW LIGHT - %d seconds\n", yellowDuration);
        sleep(yellowDuration);
    }
}

int main() {
    int redDuration = 5;    // Time in seconds for RED light
    int greenDuration = 5;  // Time in seconds for GREEN light
    int yellowDuration = 2; // Time in seconds for YELLOW light

    printf("Traffic Light Simulation\n");
    printf("=========================\n");
    printf("Press Ctrl+C to stop the simulation.\n\n");

    runTrafficLight(redDuration, greenDuration, yellowDuration);
    
    return 0;
}