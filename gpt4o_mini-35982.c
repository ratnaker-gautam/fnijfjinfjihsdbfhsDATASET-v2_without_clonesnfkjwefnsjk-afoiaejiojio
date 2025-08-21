//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

#define RED 0
#define GREEN 1
#define YELLOW 2

volatile sig_atomic_t running = 1;

void handle_sigint(int sig) {
    running = 0;
}

const char* get_light_color(int state) {
    switch(state) {
        case RED:
            return "RED";
        case GREEN:
            return "GREEN";
        case YELLOW:
            return "YELLOW";
        default:
            return "UNKNOWN";
    }
}

void initialize() {
    printf("Traffic Light Controller Initialized.\n");
    printf("Press Ctrl+C to stop the program.\n");
}

void cycle_traffic_light() {
    int light_state = RED;

    while (running) {
        switch(light_state) {
            case RED:
                printf("Light is: %s\n", get_light_color(light_state));
                sleep(5); // Red for 5 seconds
                light_state = GREEN;
                break;

            case GREEN:
                printf("Light is: %s\n", get_light_color(light_state));
                sleep(5); // Green for 5 seconds
                light_state = YELLOW;
                break;

            case YELLOW:
                printf("Light is: %s\n", get_light_color(light_state));
                sleep(2); // Yellow for 2 seconds
                light_state = RED;
                break;

            default:
                fprintf(stderr, "Invalid state encountered!\n");
                exit(EXIT_FAILURE);
        }
    }
}

int main() {
    // Set up signal handling for graceful exit
    signal(SIGINT, handle_sigint);
    
    initialize();
    cycle_traffic_light();

    printf("Traffic Light Controller shutdown. Goodbye!\n");
    return 0;
}