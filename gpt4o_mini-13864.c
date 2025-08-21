//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

#define RED_TIME 10
#define GREEN_TIME 10
#define YELLOW_TIME 3

volatile int running = 1;

void handle_sigint(int sig) {
    running = 0;
}

void traffic_light_cycle() {
    while (running) {
        // Red light
        printf("Red Light ON\n");
        fflush(stdout);
        sleep(RED_TIME);

        // Green light
        printf("Red Light OFF\n");
        printf("Green Light ON\n");
        fflush(stdout);
        sleep(GREEN_TIME);

        // Yellow light
        printf("Green Light OFF\n");
        printf("Yellow Light ON\n");
        fflush(stdout);
        sleep(YELLOW_TIME);

        // Cycle complete
        printf("Yellow Light OFF\n");
    }
}

int main() {
    signal(SIGINT, handle_sigint);

    printf("Traffic Light Controller System\n");
    printf("Press Ctrl+C to stop the system.\n");

    traffic_light_cycle();

    printf("Traffic Light Controller System stopped.\n");
    return 0;
}