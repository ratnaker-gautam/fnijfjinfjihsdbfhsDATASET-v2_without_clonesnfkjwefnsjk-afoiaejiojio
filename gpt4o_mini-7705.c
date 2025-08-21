//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t stop = 0;

void intHandler(int dummy) {
    stop = 1;
}

void displayLight(const char *color) {
    printf("\n=====================\n");
    printf("       %s\n", color);
    printf("=====================\n");
}

void trafficLightController() {
    const char *red = "RED";
    const char *green = "GREEN";
    const char *yellow = "YELLOW";
    int timeRed = 5, timeGreen = 4, timeYellow = 2; // durations in seconds

    while (!stop) {
        displayLight(red);
        sleep(timeRed);
        
        displayLight(yellow);
        sleep(timeYellow);

        displayLight(green);
        sleep(timeGreen);

        displayLight(yellow);
        sleep(timeYellow);
    }
}

int main() {
    signal(SIGINT, intHandler); // Handle CTRL+C signal

    printf("Welcome to the Artistic Traffic Light Controller!\n");
    printf("Press CTRL+C to stop the light system.\n");

    trafficLightController(); // Start the traffic light controller

    printf("Traffic Light Controller has stopped.\n");
    printf("Thank you for your patience. Drive safe!\n");
    return 0;
}