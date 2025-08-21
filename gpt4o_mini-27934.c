//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define GREEN_DURATION 5  // Duration for green light in seconds
#define YELLOW_DURATION 2 // Duration for yellow light in seconds
#define RED_DURATION 5    // Duration for red light in seconds

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

TrafficLightState current_state = RED; // Initialize traffic light state to RED

// Function to print current traffic light state
void print_light_state() {
    switch (current_state) {
        case RED:
            printf("Red Light ON\n");
            break;
        case GREEN:
            printf("Green Light ON\n");
            break;
        case YELLOW:
            printf("Yellow Light ON\n");
            break;
    }
}

// Function to handle the changing of states
void change_light_state() {
    switch (current_state) {
        case RED:
            current_state = GREEN; // Change from RED to GREEN
            break;
        case GREEN:
            current_state = YELLOW; // Change from GREEN to YELLOW
            break;
        case YELLOW:
            current_state = RED; // Change from YELLOW to RED
            break;
    }
}

// Signal handler to end the simulation gracefully
void signal_handler(int signum) {
    printf("\nTraffic light control simulation ended.\n");
    exit(signum);
}

// Main function for traffic light simulation
int main() {
    signal(SIGINT, signal_handler); // Catch termination signal

    while (1) {
        print_light_state(); // Print the current state of the traffic light
        
        // Wait for the current light duration
        switch (current_state) {
            case RED:
                sleep(RED_DURATION);
                break;
            case GREEN:
                sleep(GREEN_DURATION);
                break;
            case YELLOW:
                sleep(YELLOW_DURATION);
                break;
        }

        change_light_state(); // Change to the next light state
    }

    return 0;
}