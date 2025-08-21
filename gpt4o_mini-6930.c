//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_DURATION 15
#define GREEN_DURATION 10
#define YELLOW_DURATION 3

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

TrafficLightState currentLightState = RED;
bool running = true;

void signalHandler(int signum) {
    if (signum == SIGINT) {
        running = false;
    }
}

void displayTrafficLight(TrafficLightState state) {
    system("clear");
    switch (state) {
        case RED:
            printf("    +-----+\n");
            printf("    | RED |\n");
            printf("    +-----+\n");
            printf("  ** STOP **\n");
            break;
        case GREEN:
            printf("    +-------+\n");
            printf("    | GREEN |\n");
            printf("    +-------+\n");
            printf("  ** GO! **\n");
            break;
        case YELLOW:
            printf("    +------+\n");
            printf("    |YELLOW|\n");
            printf("    +------+\n");
            printf("  ** CAUTION **\n");
            break;
        default:
            printf("Error: Unknown traffic light state!\n");
            break;
    }
}

void changeTrafficLight() {
    switch (currentLightState) {
        case RED:
            sleep(RED_DURATION);
            currentLightState = GREEN;
            break;
        case GREEN:
            sleep(GREEN_DURATION);
            currentLightState = YELLOW;
            break;
        case YELLOW:
            sleep(YELLOW_DURATION);
            currentLightState = RED;
            break;
        default:
            fprintf(stderr, "Error: Invalid state change!\n");
            exit(EXIT_FAILURE);
    }
}

int main() {
    signal(SIGINT, signalHandler);

    printf("Traffic Light Controller\n");
    printf("=========================\n");
    printf("Press Ctrl+C to exit.\n\n");

    while (running) {
        displayTrafficLight(currentLightState);
        changeTrafficLight();
    }

    printf("\nTraffic Light Controller stopped. Goodbye!\n");
    return 0;
}