//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

volatile sig_atomic_t running = 1;

void handle_signal(int signal) {
    running = 0;
}

void display_light(int light_color) {
    switch (light_color) {
        case RED:
            printf("\rRed Light ON!   ");
            break;
        case YELLOW:
            printf("\rYellow Light ON!   ");
            break;
        case GREEN:
            printf("\rGreen Light ON!   ");
            break;
        default:
            printf("\rUnknown Light!   ");
            break;
    }
    fflush(stdout);
}

void traffic_light_controller() {
    while (running) {
        // Red Light
        display_light(RED);
        sleep(5); // Red light for 5 seconds

        // Green Light
        display_light(GREEN);
        sleep(5); // Green light for 5 seconds

        // Yellow Light
        display_light(YELLOW);
        sleep(2); // Yellow light for 2 seconds
    }

    // Reset the display to indicate shutdown
    printf("\rTraffic Light Controller Stopped.  \n");
}

int main() {
    signal(SIGINT, handle_signal);

    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n\n");

    traffic_light_controller();

    return 0;
}