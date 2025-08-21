//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum { RED, GREEN, YELLOW } LightState;

LightState currentLight = RED;
int runTrafficLight = 1;

void signalHandler(int signal) {
    runTrafficLight = 0;
}

void displayLight(LightState light) {
    switch (light) {
        case RED:
            printf("\n\n\t\t   * * * * * *   \n");
            printf("\t\t   *   RED   *   \n");
            printf("\t\t   * * * * * *   \n");
            printf("\t\t      * * *     \n");
            break;
        case GREEN:
            printf("\n\n\t\t   * * * * * *   \n");
            printf("\t\t   *  GREEN  *   \n");
            printf("\t\t   * * * * * *   \n");
            printf("\t\t      * * *     \n");
            break;
        case YELLOW:
            printf("\n\n\t\t   * * * * * *   \n");
            printf("\t\t   * YELLOW *    \n");
            printf("\t\t   * * * * * *   \n");
            printf("\t\t      * * *     \n");
            break;
    }
    fflush(stdout);
}

void trafficLightCycle() {
    while (runTrafficLight) {
        // Red Light Duration
        currentLight = RED;
        displayLight(currentLight);
        sleep(5); // Red light duration
        
        // Green Light Duration
        currentLight = GREEN;
        displayLight(currentLight);
        sleep(5); // Green light duration
        
        // Yellow Light Duration
        currentLight = YELLOW;
        displayLight(currentLight);
        sleep(2); // Yellow light duration
    }
}

int main() {
    signal(SIGINT, signalHandler); // Handle CTRL+C to exit gracefully

    printf("Traffic Light Controller\n");
    printf("Press CTRL+C to stop the program.\n\n");

    trafficLightCycle();

    printf("Traffic Light Controller stopped. Goodbye!\n");
    return 0;
}