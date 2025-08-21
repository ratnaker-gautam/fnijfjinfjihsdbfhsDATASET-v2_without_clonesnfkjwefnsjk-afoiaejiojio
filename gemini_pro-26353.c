//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define LIGHT_DURATION_RED 5
#define LIGHT_DURATION_YELLOW 2
#define LIGHT_DURATION_GREEN 3

#define NUM_LIGHTS 3

volatile bool running = true;

void traffic_light_controller(int signal) {
    static int current_light = GREEN;
    static int light_duration = LIGHT_DURATION_GREEN;

    if (running) {
        printf("Traffic light is now %s\n", current_light == RED ? "RED" : (current_light == YELLOW ? "YELLOW" : "GREEN"));

        light_duration--;
        if (light_duration == 0) {
            current_light = (current_light + 1) % NUM_LIGHTS;
            light_duration = current_light == RED ? LIGHT_DURATION_RED : (current_light == YELLOW ? LIGHT_DURATION_YELLOW : LIGHT_DURATION_GREEN);
        }

        // Set the traffic light hardware accordingly
        // ...

        alarm(1);
    }
}

int main(void) {
    // Set up the traffic light hardware
    // ...

    // Set up the signal handler
    signal(SIGALRM, traffic_light_controller);

    // Start the traffic light controller
    alarm(1);

    // Wait for the user to press Ctrl+C to stop the program
    while (running) {
        pause();
    }

    // Clean up the traffic light hardware
    // ...

    return 0;
}