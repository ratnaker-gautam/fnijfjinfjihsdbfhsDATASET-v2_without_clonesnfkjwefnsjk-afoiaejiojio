//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function
#include <signal.h> // For handling signals

// Define the states of the traffic light
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

TrafficLightState current_state;

// Function declarations
void start_traffic_light();
void change_light();
void signal_handler(int signum);

int main() {
    // Setup signal handling for graceful exit
    signal(SIGINT, signal_handler);
    
    // Initiate the traffic light controller
    start_traffic_light();

    return 0;
}

void start_traffic_light() {
    // Initially set to RED state
    current_state = RED;

    while (1) {
        // Change the light based on the current state
        change_light();
        // Introducing a delay before moving to the next state
        switch (current_state) {
            case RED:
                sleep(5); // Red light for 5 seconds
                break;
            case GREEN:
                sleep(5); // Green light for 5 seconds
                break;
            case YELLOW:
                sleep(2); // Yellow light for 2 seconds
                break;
        }
    }
}

// Function to change the light and print its status
void change_light() {
    switch (current_state) {
        case RED:
            printf("Light is RED. Stop!\n");
            current_state = GREEN; // Switch to GREEN
            break;
        case GREEN:
            printf("Light is GREEN. Go!\n");
            current_state = YELLOW; // Switch to YELLOW
            break;
        case YELLOW:
            printf("Light is YELLOW. Prepare to stop!\n");
            current_state = RED; // Switch back to RED
            break;
    }
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("\nTraffic Light Controller shutting down...\n");
        exit(0); // Exit the program on interrupt signal
    }
}