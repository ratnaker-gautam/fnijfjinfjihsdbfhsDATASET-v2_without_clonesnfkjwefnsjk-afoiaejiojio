//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

TrafficLightState current_state = RED;
int running = 1;

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nStopping Traffic Light Control...\n");
        running = 0;
    }
}

void display_light(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\r[RED]   O  O  O\n");
            break;
        case YELLOW:
            printf("\r[ YELLOW ] O  O\n");
            break;
        case GREEN:
            printf("\r   [GREEN] O  O  O  O\n");
            break;
    }
    fflush(stdout);
}

void traffic_light_controller() {
    while (running) {
        display_light(RED);
        sleep(3); // Red light for 3 seconds
        current_state = GREEN;

        display_light(GREEN);
        sleep(2); // Green light for 2 seconds
        current_state = YELLOW;

        display_light(YELLOW);
        sleep(1); // Yellow light for 1 second
        current_state = RED;
    }
}

int main() {
    signal(SIGINT, signal_handler);

    printf("Traffic Light Controller\n");
    printf("Press Ctrl+C to stop the program.\n");

    traffic_light_controller();

    printf("Traffic Light Controller has stopped.\n");
    return 0;
}