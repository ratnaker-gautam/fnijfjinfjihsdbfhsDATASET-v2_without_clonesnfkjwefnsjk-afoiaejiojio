//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Define the states of the traffic light
enum light_states {
    RED,
    YELLOW,
    GREEN
};

// Define the timeouts for each state
int timeouts[] = {
    5, // RED
    1, // YELLOW
    5  // GREEN
};

// Define the current state of the traffic light
enum light_states state = RED;

// Define the next state of the traffic light
enum light_states next_state = YELLOW;

// Define the signal handler for SIGALRM
void alarm_handler(int sig) {
    // Update the current state of the traffic light
    state = next_state;
    
    // Calculate the next state
    switch (state) {
        case RED:
            next_state = GREEN;
            break;
        case YELLOW:
            next_state = RED;
            break;
        case GREEN:
            next_state = YELLOW;
            break;
    }
    
    // Print the current state of the traffic light
    switch (state) {
        case RED:
            printf("The light is RED.\n");
            break;
        case YELLOW:
            printf("The light is YELLOW.\n");
            break;
        case GREEN:
            printf("The light is GREEN.\n");
            break;
    }

    // Set the alarm for the next timeout
    alarm(timeouts[state]);
}

int main(int argc, char **argv) {
    // Register the signal handler for SIGALRM
    signal(SIGALRM, alarm_handler);

    // Set the initial alarm for the first timeout
    alarm(timeouts[state]);

    // Keep the program running
    while (1) {
        sleep(1);
    }

    return 0;
}