//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

// Define the signal handler for the SIGALRM signal
void handle_alarm(int signum) {
    printf("Alarm!\n");
}

// Define the main function
int main() {
    // Initialize the traffic light state
    int state = 0;

    // Set up the signal handler for the SIGALRM signal
    signal(SIGALRM, handle_alarm);

    // Set the initial timer
    alarm(5);

    // Loop indefinitely
    while (1) {
        // Wait for the timer to expire
        pause();

        // Print the current state of the traffic light
        printf("Traffic light state: ");
        switch (state) {
            case 0:
                printf("Green\n");
                break;
            case 1:
                printf("Yellow\n");
                break;
            case 2:
                printf("Red\n");
                break;
            default:
                printf("Error\n");
                break;
        }

        // Change the traffic light state
        state = (state + 1) % 3;

        // Set the timer for the next state
        alarm(5 - state);
    }

    // Return 0 to indicate successful program execution
    return 0;
}