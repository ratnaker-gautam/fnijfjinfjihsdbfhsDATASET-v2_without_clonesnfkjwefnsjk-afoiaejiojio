//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function
#include <signal.h> // For handling signals

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

TrafficLightState current_state = RED; // Start with RED light

void printTrafficLight(TrafficLightState state) {
    // Clear the screen
    printf("\033[H\033[J");

    switch (state) {
        case RED:
            printf("   RED   \n");
            printf("   ███   \n");
            printf("   ███   \n");
            printf("   ███   \n");
            printf("----------\n");
            printf("   GREEN  \n");
            printf("   YELLOW \n");
            break;
        case GREEN:
            printf("   RED   \n");
            printf("   ███   \n");
            printf("   ███   \n");
            printf("   ███   \n");
            printf("----------\n");
            printf("   ███   \n");
            printf("   ███   \n");
            printf("   ███   \n");
            break;
        case YELLOW:
            printf("   RED   \n");
            printf("   ███   \n");
            printf("   ███   \n");
            printf("   ███   \n");
            printf("----------\n");
            printf("   GREEN  \n");
            printf("   ███   \n");
            printf("   ███   \n");
            break;
    }
}

void signalHandler(int signal) {
    if (signal == SIGINT) {
        printf("\nTraffic Light Controller shutting down...\n");
        exit(0);
    }
}

void changeLight() {
    sleep(5); // RED light duration
    current_state = GREEN;
    printTrafficLight(current_state);
    sleep(5); // GREEN light duration
    current_state = YELLOW;
    printTrafficLight(current_state);
    sleep(2); // YELLOW light duration
    current_state = RED;
    printTrafficLight(current_state);
}

int main() {
    signal(SIGINT, signalHandler);  // Register signal handler for Ctrl+C

    // Start traffic light control loop
    while (1) {
        printTrafficLight(current_state);
        changeLight();
    }

    return 0;
}