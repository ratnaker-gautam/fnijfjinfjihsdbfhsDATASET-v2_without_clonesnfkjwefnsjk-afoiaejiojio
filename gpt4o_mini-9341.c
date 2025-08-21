//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

// Function prototypes
void signal_handler(int signal);
void change_light(int light);
const char* get_light_color(int light);

// Global variable to control the running state of the program
volatile sig_atomic_t running = 1;

int main() {
    // Setting up signal handling for graceful exit
    signal(SIGINT, signal_handler);

    int current_light = RED;

    while (running) {
        // Change to the next light
        change_light(current_light);

        // Update current light based on traffic light sequence
        if (current_light == RED) {
            current_light = GREEN; // red -> green
            sleep(5); // green light duration
        } else if (current_light == GREEN) {
            current_light = YELLOW; // green -> yellow
            sleep(2); // yellow light duration
        } else if (current_light == YELLOW) {
            current_light = RED; // yellow -> red
            sleep(3); // red light duration
        }
    }

    printf("\nTraffic light controller has been halted.\n");
    return 0;
}

// Function to change the light and display the color
void change_light(int light) {
    printf("\rCurrent Light: %s   ", get_light_color(light));
    fflush(stdout); // Force output to the console immediately
}

// Function to retrieve the name of the light color
const char* get_light_color(int light) {
    switch (light) {
        case RED:
            return "RED";
        case YELLOW:
            return "YELLOW";
        case GREEN:
            return "GREEN";
        default:
            return "INVALID";
    }
}

// Signal handler to terminate the program gracefully
void signal_handler(int signal) {
    if (signal == SIGINT) {
        running = 0; // Set running to false to stop the loop
    }
}