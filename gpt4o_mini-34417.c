//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Define traffic light states
typedef enum { RED, GREEN, YELLOW } TrafficLightState;

// Function prototypes
void signal_handler(int signum);
void display_traffic_light(TrafficLightState state);
void change_light();

// Global variable to control the program loop
volatile sig_atomic_t stop_program = 0;

int main() {
    // Set up signal handling for graceful termination
    signal(SIGINT, signal_handler);

    // Initialize traffic light state to RED
    TrafficLightState current_state = RED;

    // Start the traffic light control loop
    while (!stop_program) {
        // Update the traffic light display
        display_traffic_light(current_state);

        // Change light according to the current state
        change_light();

        // Sleep for a specific time based on the current state
        switch (current_state) {
            case RED:
                sleep(5); // RED lasts 5 seconds
                current_state = GREEN;
                break;
            case GREEN:
                sleep(5); // GREEN lasts 5 seconds
                current_state = YELLOW;
                break;
            case YELLOW:
                sleep(2); // YELLOW lasts 2 seconds
                current_state = RED;
                break;
            default:
                current_state = RED; // Default fallback
                break;
        }
    }

    printf("\nTraffic light controller has stopped.\n");
    return 0;
}

// Signal handler for SIGINT (Ctrl+C)
void signal_handler(int signum) {
    stop_program = 1;
}

// Function to display the current state of the traffic light
void display_traffic_light(TrafficLightState state) {
    system("clear"); // Clear the console for a fresh output
    switch (state) {
        case RED:
            printf("    +-------+\n");
            printf("    |  RED  |\n");
            printf("    |   ●   |\n");
            printf("    +-------+\n");
            printf("\nSTOP! Don't cross!\n");
            break;
        case GREEN:
            printf("    +-------+\n");
            printf("    | GREEN  |\n");
            printf("    |   ●   |\n");
            printf("    +-------+\n");
            printf("\nGO! Safe to cross!\n");
            break;
        case YELLOW:
            printf("    +-------+\n");
            printf("    | YELLOW |\n");
            printf("    |   ●   |\n");
            printf("    +-------+\n");
            printf("\nCAUTION! Prepare to stop!\n");
            break;
        default:
            break;
    }
}

// Function to change the traffic light
void change_light() {
    printf("Changing light...\n");
    fflush(stdout); // Ensure the message is printed before sleep
}