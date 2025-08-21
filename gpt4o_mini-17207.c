//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Define constants for the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Function prototypes for the traffic light behavior
void init_signal_handling();
void signal_handler(int signal);
void start_traffic_light();
void change_light(int *current_light);

volatile sig_atomic_t running = 1; // to keep track of the running state

// Main function to set up the traffic light system
int main() {
    init_signal_handling();
    printf("Starting Traffic Light Controller\n");
    start_traffic_light();
    return 0;
}

// Function to initialize signal handling
void init_signal_handling() {
    struct sigaction sa;
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    // Handle interrupt signal (Ctrl+C)
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("Failed to set up signal handling");
        exit(EXIT_FAILURE);
    }
}

// Signal handler function
void signal_handler(int signal) {
    if (signal == SIGINT) {
        running = 0; // Set running to 0 to stop the traffic light controller
    }
}

// Function to start the traffic light logic
void start_traffic_light() {
    int current_light = RED; // Start with the red light
    while (running) {
        change_light(&current_light);
    }
    printf("Traffic Light Controller stopped.\n");
}

// Function to change the light state
void change_light(int *current_light) {
    switch (*current_light) {
        case RED:
            printf("Red Light ON\n");
            sleep(5); // Red light duration
            *current_light = GREEN; // Change to green
            break;
        case YELLOW:
            printf("Yellow Light ON\n");
            sleep(2); // Yellow light duration
            *current_light = RED; // Change to red
            break;
        case GREEN:
            printf("Green Light ON\n");
            sleep(5); // Green light duration
            *current_light = YELLOW; // Change to yellow
            break;
    }
}

// For a more comprehensive traffic control system, you could add pedestrian signals.
// This basic implementation only handles the three main light states.