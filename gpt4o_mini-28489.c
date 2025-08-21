//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLight;

volatile sig_atomic_t keep_running = 1;

void handle_signal(int signal) {
    keep_running = 0; // Stop the program gracefully
}

void display_light(TrafficLight light) {
    switch (light) {
        case RED:
            printf("\033[31mStop\033[0m\n"); // Red
            break;
        case GREEN:
            printf("\033[32mGo\033[0m\n");   // Green
            break;
        case YELLOW:
            printf("\033[33mCaution\033[0m\n"); // Yellow
            break;
    }
    fflush(stdout);
}

void traffic_light_cycle() {
    TrafficLight light = RED;
    int cycle_time = 0;

    while (keep_running) {
        switch (light) {
            case RED:
                display_light(RED);
                sleep(3);
                light = GREEN;
                cycle_time++;
                break;
            case GREEN:
                display_light(GREEN);
                sleep(4);
                light = YELLOW;
                cycle_time++;
                break;
            case YELLOW:
                display_light(YELLOW);
                sleep(2);
                light = RED;
                cycle_time++;
                break;
        }

        if (cycle_time >= 10) {
            printf("\033[34m--- Switching to Night Mode! ---\033[0m\n");
            sleep(2);
            light = RED; // Set light back to RED for night mode
        }
    }
}

int main() {
    signal(SIGINT, handle_signal); // Handle graceful exit on Ctrl+C

    printf("Welcome to the Traffic Light Controller!\n");
    printf("Press CTRL+C to stop the program.\n");

    traffic_light_cycle();

    printf("Traffic Light Controller stopped. Have a nice day!\n");
    return 0;
}