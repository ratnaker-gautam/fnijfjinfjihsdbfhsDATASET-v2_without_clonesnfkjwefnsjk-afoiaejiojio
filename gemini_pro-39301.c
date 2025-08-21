//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define RESET   "\033[0m"

volatile int stop = 0;

void sigint_handler(int signum) {
    stop = 1;
}

int main() {
    // Register signal handler for SIGINT
    signal(SIGINT, sigint_handler);

    // Define the traffic light states
    enum {
        RED_STATE,
        YELLOW_STATE,
        GREEN_STATE
    } state = RED_STATE;

    // Define the time delays for each state
    const int red_delay = 5;
    const int yellow_delay = 2;
    const int green_delay = 7;

    while (!stop) {
        // Display the current traffic light state
        switch (state) {
            case RED_STATE:
                printf(RED "   RED   " RESET);
                break;
            case YELLOW_STATE:
                printf(YELLOW "  YELLOW  " RESET);
                break;
            case GREEN_STATE:
                printf(GREEN "  GREEN  " RESET);
                break;
        }

        // Sleep for the appropriate time delay
        switch (state) {
            case RED_STATE:
                sleep(red_delay);
                break;
            case YELLOW_STATE:
                sleep(yellow_delay);
                break;
            case GREEN_STATE:
                sleep(green_delay);
                break;
        }

        // Advance to the next state
        state = (state + 1) % 3;
    }

    // Exit the program
    return 0;
}