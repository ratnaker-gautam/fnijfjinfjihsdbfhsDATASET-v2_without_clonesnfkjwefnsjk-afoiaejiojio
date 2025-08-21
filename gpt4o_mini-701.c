//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define GREEN_DURATION 30
#define YELLOW_DURATION 5
#define RED_DURATION 30

volatile sig_atomic_t stop_signal = false;

void handle_signal(int signum) {
    stop_signal = true;
}

void display_light(const char *light_color) {
    printf("\033[0;32m%s\033[0m\n", light_color);  // Colorized output
}

void traffic_light_cycle() {
    while (!stop_signal) {
        // Green light
        display_light("GREEN LIGHT - GO!");
        sleep(GREEN_DURATION);

        // Yellow light
        display_light("YELLOW LIGHT - SLOW DOWN!");
        sleep(YELLOW_DURATION);

        // Red light
        display_light("RED LIGHT - STOP!");
        sleep(RED_DURATION);
    }
}

void set_up_signal_handler() {
    struct sigaction action;
    action.sa_handler = handle_signal;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    if (sigaction(SIGINT, &action, NULL) == -1) {
        perror("Error setting up signal handler");
        exit(EXIT_FAILURE);
    }
}

void display_instructions() {
    printf("Traffic Light Controller\n");
    printf("Press Ctrl + C to stop the traffic light simulation.\n");
}

int main() {
    // Set up signal handler for graceful exit
    set_up_signal_handler();
    
    // Show instructions to the user
    display_instructions();
    
    // Start the traffic light cycle
    traffic_light_cycle();
    
    // Final cleanup message
    printf("\nTraffic Light Simulation Stopped. Goodbye!\n");
    
    return 0;
}