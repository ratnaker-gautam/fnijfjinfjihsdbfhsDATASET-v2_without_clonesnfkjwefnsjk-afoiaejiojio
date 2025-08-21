//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

// Traffic light states
#define RED 0
#define GREEN 1
#define YELLOW 2

// Traffic light colors
#define RED_COLOR "\x1b[31mRED\x1b[0m"
#define GREEN_COLOR "\x1b[32mGREEN\x1b[0m"
#define YELLOW_COLOR "\x1b[33mYELLOW\x1b[0m"

// Traffic light duration (in seconds)
#define RED_DURATION 10
#define GREEN_DURATION 15
#define YELLOW_DURATION 5

// Function to handle the SIGINT signal (Ctrl+C)
void handle_sigint(int sig) {
    printf("\nTraffic light controller interrupted.\n");
    exit(EXIT_SUCCESS);
}

// Function to display the current traffic light state
void display_traffic_light(int state) {
    switch (state) {
        case RED:
            printf("%s\n", RED_COLOR);
            break;
        case GREEN:
            printf("%s\n", GREEN_COLOR);
            break;
        case YELLOW:
            printf("%s\n", YELLOW_COLOR);
            break;
        default:
            printf("Invalid traffic light state.\n");
            break;
    }
}

// Function to control the traffic light
void control_traffic_light(int *state) {
    while (1) {
        // Display the current traffic light state
        display_traffic_light(*state);

        // Wait for the specified duration
        switch (*state) {
            case RED:
                sleep(RED_DURATION);
                break;
            case GREEN:
                sleep(GREEN_DURATION);
                break;
            case YELLOW:
                sleep(YELLOW_DURATION);
                break;
            default:
                break;
        }

        // Change the traffic light state
        *state = (*state + 1) % 3;
    }
}

int main() {
    // Register the SIGINT signal handler
    signal(SIGINT, handle_sigint);

    // Initialize the traffic light state
    int state = RED;

    // Control the traffic light
    control_traffic_light(&state);

    return EXIT_SUCCESS;
}