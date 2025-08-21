//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RESET   "\033[0m"

int main() {
    // Define the states of the traffic light
    enum state {
        RED_STATE,
        YELLOW_STATE,
        GREEN_STATE
    };

    // Define the duration of each state (in seconds)
    int red_duration = 3;
    int yellow_duration = 1;
    int green_duration = 5;

    // Initialize the state to RED
    enum state state = RED_STATE;

    // Main loop
    while (1) {
        // Print the current state of the traffic light
        switch (state) {
            case RED_STATE:
                printf(RED "RED" RESET);
                break;
            case YELLOW_STATE:
                printf(YELLOW "YELLOW" RESET);
                break;
            case GREEN_STATE:
                printf(GREEN "GREEN" RESET);
                break;
        }

        // Wait for the appropriate duration
        switch (state) {
            case RED_STATE:
                sleep(red_duration);
                break;
            case YELLOW_STATE:
                sleep(yellow_duration);
                break;
            case GREEN_STATE:
                sleep(green_duration);
                break;
        }

        // Advance the state
        switch (state) {
            case RED_STATE:
                state = YELLOW_STATE;
                break;
            case YELLOW_STATE:
                state = GREEN_STATE;
                break;
            case GREEN_STATE:
                state = RED_STATE;
                break;
        }
    }

    return 0;
}