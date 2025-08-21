//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>

#define GREEN_DURATION 10
#define YELLOW_DURATION 3
#define RED_DURATION 10

typedef enum { RED, GREEN, YELLOW } LightState;

volatile sig_atomic_t stop_signal = 0;

void handle_signal(int signal) {
    stop_signal = 1;
}

void print_light_state(LightState state) {
    switch(state) {
        case RED:
            printf("\033[31mRED\033[0m\n");
            break;
        case GREEN:
            printf("\033[32mGREEN\033[0m\n");
            break;
        case YELLOW:
            printf("\033[33mYELLOW\033[0m\n");
            break;
    }
}

void delay(int seconds) {
    sleep(seconds);
}

void traffic_light_controller() {
    LightState currentLight = GREEN;

    while (!stop_signal) {
        switch (currentLight) {
            case GREEN:
                print_light_state(GREEN);
                delay(GREEN_DURATION);
                currentLight = YELLOW;
                break;
            case YELLOW:
                print_light_state(YELLOW);
                delay(YELLOW_DURATION);
                currentLight = RED;
                break;
            case RED:
                print_light_state(RED);
                delay(RED_DURATION);
                currentLight = GREEN;
                break;
        }
    }

    printf("Traffic light controller stopped.\n");
}

void display_instructions() {
    printf("Traffic Light Controller\n");
    printf("Press Ctrl+C to stop the controller.\n");
    printf("Current State Duration:\n");
    printf("GREEN - %d seconds\n", GREEN_DURATION);
    printf("YELLOW - %d seconds\n", YELLOW_DURATION);
    printf("RED - %d seconds\n", RED_DURATION);
}

int main() {
    // Register signal handler for graceful shutdown
    signal(SIGINT, handle_signal);
    
    display_instructions();

    printf("Starting traffic light controller...\n\n");
    traffic_light_controller();

    return 0;
}