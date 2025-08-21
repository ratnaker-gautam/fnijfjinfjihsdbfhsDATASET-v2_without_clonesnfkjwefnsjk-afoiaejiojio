//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Color codes for ANSI escape sequences
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

// Traffic light states
#define STATE_RED 0
#define STATE_YELLOW 1
#define STATE_GREEN 2

// Constants for timing
#define RED_TIME 5
#define YELLOW_TIME 1
#define GREEN_TIME 4

// Global variables for the current state and countdowns
int current_state = STATE_RED;
int red_countdown = RED_TIME;
int yellow_countdown = YELLOW_TIME;
int green_countdown = GREEN_TIME;

// Function to print the current traffic light status and countdowns
void print_status() {
    printf("\n=========== Traffic Light Status ===========\n");
    printf("Current state: ");
    switch (current_state) {
        case STATE_RED:
            printf(RED "RED" RESET);
            break;
        case STATE_YELLOW:
            printf(YELLOW "YELLOW" RESET);
            break;
        case STATE_GREEN:
            printf(GREEN "GREEN" RESET);
            break;
    }
    printf("\nCountdowns:\n");
    printf("Red: %d seconds\n", red_countdown);
    printf("Yellow: %d seconds\n", yellow_countdown);
    printf("Green: %d seconds\n", green_countdown);
}

// Function to handle the state transitions and countdowns
void update_status() {
    // Decrement countdowns
    red_countdown--;
    yellow_countdown--;
    green_countdown--;

    // State transitions
    if (current_state == STATE_RED && red_countdown <= 0) {
        current_state = STATE_YELLOW;
        yellow_countdown = YELLOW_TIME;
    } else if (current_state == STATE_YELLOW && yellow_countdown <= 0) {
        current_state = STATE_GREEN;
        green_countdown = GREEN_TIME;
    } else if (current_state == STATE_GREEN && green_countdown <= 0) {
        current_state = STATE_RED;
        red_countdown = RED_TIME;
    }
}

// Main function
int main() {
    // Initialize paranoid security measures
    alarm(10); // Set an alarm to terminate the program if it runs for too long
    atexit(printf("Exiting...")); // Register a function to be executed when the program exits

    // Infinite loop to simulate the traffic light controller
    while (1) {
        // Print status
        print_status();

        // Update status
        update_status();

        // Wait 1 second
        sleep(1);
    }

    return 0;
}