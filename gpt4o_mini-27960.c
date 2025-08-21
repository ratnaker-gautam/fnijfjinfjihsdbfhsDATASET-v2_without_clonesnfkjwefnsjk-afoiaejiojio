//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

volatile sig_atomic_t running = true;

void handle_sigint(int sig) {
    running = false;
}

void display_traffic_light(const char* light_color) {
    printf("\rCurrent Light: %s    ", light_color);
    fflush(stdout);
}

void traffic_light_controller() {
    // Signal handling for graceful exit
    signal(SIGINT, handle_sigint);

    while (running) {
        // Red light phase
        display_traffic_light("RED");
        sleep(RED_DURATION);  // Red light duration
        
        // Yellow light phase
        display_traffic_light("YELLOW");
        sleep(YELLOW_DURATION);  // Yellow light duration
        
        // Green light phase
        display_traffic_light("GREEN");
        sleep(GREEN_DURATION);  // Green light duration
    }

    // Final message after exiting loop
    printf("\nTraffic Light Controller stopped.\n");
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n\n");

    traffic_light_controller();

    return 0;
}