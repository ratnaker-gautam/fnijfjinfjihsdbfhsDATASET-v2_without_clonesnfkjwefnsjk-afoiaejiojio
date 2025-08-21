//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 2

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

volatile bool running = true;

void handle_signal(int sig) {
    running = false;
}

void display_light(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\033[31mRed Light: Stop!\033[0m\n");
            break;
        case GREEN:
            printf("\033[32mGreen Light: Go!\033[0m\n");
            break;
        case YELLOW:
            printf("\033[33mYellow Light: Caution!\033[0m\n");
            break;
    }
}

void run_traffic_light_cycle() {
    TrafficLightState current_state;

    while (running) {
        // Red light phase
        current_state = RED;
        display_light(current_state);
        sleep(RED_LIGHT_DURATION);

        // Green light phase
        current_state = GREEN;
        display_light(current_state);
        sleep(GREEN_LIGHT_DURATION);

        // Yellow light phase
        current_state = YELLOW;
        display_light(current_state);
        sleep(YELLOW_LIGHT_DURATION);
    }
    printf("Traffic light program has been stopped.\n");
}

void setup_signal_handler() {
    struct sigaction sa;
    
    sa.sa_handler = handle_signal;
    sa.sa_flags = 0; // No special flags
    sigemptyset(&sa.sa_mask);
    
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    printf("Traffic Light Controller\n");
    printf("Press Ctrl+C to stop the program.\n");

    setup_signal_handler();
    run_traffic_light_cycle();

    return 0;
}