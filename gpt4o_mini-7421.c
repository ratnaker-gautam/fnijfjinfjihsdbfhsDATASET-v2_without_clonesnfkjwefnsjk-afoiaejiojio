//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

volatile sig_atomic_t keepRunning = 1;

void handle_sigint(int sig) {
    keepRunning = 0;
}

void display_signal(const char* color) {
    printf("\nCurrent Signal: %s\n", color);
    fflush(stdout);
    sleep(2);
}

void traffic_light_controller() {
    while (keepRunning) {
        // RED light
        display_signal("RED");
        sleep(RED_DURATION);

        // YELLOW light
        display_signal("YELLOW");
        sleep(YELLOW_DURATION);

        // GREEN light
        display_signal("GREEN");
        sleep(GREEN_DURATION);
    }
}

void print_instructions() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n");
    printf("Traffic lights will cycle through RED, YELLOW, and GREEN.\n");
}

int main() {
    signal(SIGINT, handle_sigint);
    print_instructions();

    traffic_light_controller();

    printf("Traffic light simulation stopped. Goodbye!\n");
    return EXIT_SUCCESS;
}