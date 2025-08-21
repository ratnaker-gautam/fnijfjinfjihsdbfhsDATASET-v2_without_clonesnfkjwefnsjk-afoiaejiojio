//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t stop = 0;

// Function to handle interrupt signal (e.g., Ctrl+C)
void handle_sigint(int sig) {
    stop = 1;
}

// Function to display traffic light status
void displayTrafficLight(const char *color) {
    printf("\n");
    printf(" =================== \n");
    printf("   Traffic Light :   \n");
    printf("      %s       \n", color);
    printf(" =================== \n");
}

int main() {
    // Register the signal handler for graceful termination
    signal(SIGINT, handle_sigint);

    printf("Traffic Light Controller Initialized. Press Ctrl+C to stop.\n\n");

    while (!stop) {
        // Green light
        displayTrafficLight("GREEN");
        sleep(5); // Green light duration

        // Yellow light
        displayTrafficLight("YELLOW");
        sleep(2); // Yellow light duration

        // Red light
        displayTrafficLight("RED");
        sleep(5); // Red light duration

        // Clear the console (for a cleaner output)
        // System command is platform-dependent, using ANSI escape code
        printf("\033[H\033[J");
    }

    // Thank the user for following traffic signals
    printf("Thank you for observing traffic signals! Stay safe on the road!\n");

    return 0;
}