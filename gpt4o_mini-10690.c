//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define RED_DURATION    5
#define GREEN_DURATION  5
#define YELLOW_DURATION 2

volatile sig_atomic_t stop_signal = 0;

// Signal handler for cleanup
void handle_sigint(int sig) {
    stop_signal = 1;
}

// Function to simulate the traffic light control
void traffic_light_control() {
    while (!stop_signal) {
        // RED LIGHT
        printf("\n========================\n");
        printf("         RED LIGHT     \n");
        printf("========================\n");
        sleep(RED_DURATION);
        
        // YELLOW LIGHT
        printf("\n========================\n");
        printf("       YELLOW LIGHT    \n");
        printf("========================\n");
        sleep(YELLOW_DURATION);
        
        // GREEN LIGHT
        printf("\n========================\n");
        printf("       GREEN LIGHT     \n");
        printf("========================\n");
        sleep(GREEN_DURATION);
    }
}

// Main function
int main() {
    // Setup signal handling for clean exit
    signal(SIGINT, handle_sigint);

    printf("Welcome to the fabulous Traffic Light Controller!\n");
    printf("Press Ctrl+C to stop the simulation at any time!\n");
    
    // Start controlling traffic lights
    traffic_light_control();
    
    // Exit message
    printf("\nTraffic light control has been stopped. Goodbye!\n");
    return 0;
}