//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

// Time definitions for traffic signals in seconds
#define RED_DURATION 30
#define YELLOW_DURATION 5
#define GREEN_DURATION 25

// Function to handle signal interruption
void handle_signal(int sig) {
    printf("\nTraffic Light System shutting down gracefully...\n");
    exit(0);
}

// Function to simulate a traffic light cycle
void traffic_light_cycle() {
    while (true) {
        // RED LIGHT
        printf("\033[31m[TRF_LIGHT] RED: Stop! The streets are not safe. \033[0m\n");
        sleep(RED_DURATION);
        
        // YELLOW LIGHT
        printf("\033[33m[TRF_LIGHT] YELLOW: Caution! Prepare for the unexpected. \033[0m\n");
        sleep(YELLOW_DURATION);
        
        // GREEN LIGHT
        printf("\033[32m[TRF_LIGHT] GREEN: Go! But tread carefully in the neon jungle. \033[0m\n");
        sleep(GREEN_DURATION);
        
        // Transition print statements
        printf("\033[34m[TRF_SYSTEM] Scanning the streets for anomalies...\033[0m\n");
        sleep(2);
        printf("\033[36m[TRF_SYSTEM] Anomalies detected, adjusting timing...\033[0m\n");
        sleep(2);
    }
}

int main() {
    // Register signal handler to catch Ctrl+C interruption
    signal(SIGINT, handle_signal);
    
    // Initialize traffic light control variables
    printf("\033[35m[CYBER TRAFFIC SYSTEM] Booting up... Systems online.\033[0m\n");
    sleep(1);
    
    printf("\033[35m[CYBER TRAFFIC SYSTEM] Initiating traffic light protocol...\033[0m\n");
    sleep(1);
    
    // Start the traffic light cycle
    traffic_light_cycle();
    
    return 0;
}