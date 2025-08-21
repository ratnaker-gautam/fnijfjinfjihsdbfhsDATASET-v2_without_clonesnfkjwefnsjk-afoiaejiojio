//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define GREEN_DURATION 5
#define YELLOW_DURATION 2
#define RED_DURATION 5

typedef enum {
    RED,
    RED_YELLOW,
    GREEN,
    YELLOW
} TrafficLightState;

TrafficLightState current_state;
bool running = true;

void signal_handler(int signal) {
    if (signal == SIGINT) {
        running = false;
    }
}

void display_light(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\033[1;31m"); // Set text color to red
            printf("Red Light is ON\n");
            printf("\033[0m"); // Reset text color
            break;
        case RED_YELLOW:
            printf("\033[1;33m"); // Set text color to yellow
            printf("Red & Yellow Light is ON\n");
            printf("\033[0m");
            break;
        case GREEN:
            printf("\033[1;32m"); // Set text color to green
            printf("Green Light is ON\n");
            printf("\033[0m");
            break;
        case YELLOW:
            printf("\033[1;33m"); // Set text color to yellow
            printf("Yellow Light is ON\n");
            printf("\033[0m");
            break;
    }
}

void traffic_light_controller() {
    while (running) {
        current_state = RED;
        display_light(current_state);
        sleep(RED_DURATION);

        current_state = RED_YELLOW;
        display_light(current_state);
        sleep(YELLOW_DURATION);

        current_state = GREEN;
        display_light(current_state);
        sleep(GREEN_DURATION);

        current_state = YELLOW;
        display_light(current_state);
        sleep(YELLOW_DURATION);
    }
}

void instructions() {
    printf("Traffic Light Controller Program\n");
    printf("Press Ctrl+C to stop the program safely.\n\n");
}

int main() {
    signal(SIGINT, signal_handler);
    instructions();
    traffic_light_controller();

    printf("Traffic Light Controller stopped.\n");
    return 0;
}