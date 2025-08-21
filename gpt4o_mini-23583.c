//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define RED_DURATION 5
#define GREEN_DURATION 5
#define YELLOW_DURATION 2

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} LightState;

volatile LightState currentLight = OFF;

void signal_handler(int sig) {
    if (sig == SIGINT) {
        printf("\nTraffic light controller is shutting down...\n");
        currentLight = OFF;
        exit(0);
    }
}

void display_light(LightState state) {
    switch (state) {
        case RED:
            printf("\rLight: RED    | Duration: %d seconds", RED_DURATION);
            fflush(stdout);
            break;
        case GREEN:
            printf("\rLight: GREEN  | Duration: %d seconds", GREEN_DURATION);
            fflush(stdout);
            break;
        case YELLOW:
            printf("\rLight: YELLOW | Duration: %d seconds", YELLOW_DURATION);
            fflush(stdout);
            break;
        case OFF:
            printf("\rLight: OFF    ");
            fflush(stdout);
            break;
    }
}

void run_traffic_light() {
    while (1) {
        currentLight = RED;
        display_light(currentLight);
        sleep(RED_DURATION);

        currentLight = GREEN;
        display_light(currentLight);
        sleep(GREEN_DURATION);

        currentLight = YELLOW;
        display_light(currentLight);
        sleep(YELLOW_DURATION);
    }
}

void setup_signal_handler() {
    struct sigaction sa;
    sa.sa_handler = signal_handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
}

int main() {
    setup_signal_handler();
    
    printf("Traffic Light Controller Initialized.\n");
    printf("Press Ctrl+C to shut down the controller.\n\n");

    run_traffic_light();

    return 0;
}