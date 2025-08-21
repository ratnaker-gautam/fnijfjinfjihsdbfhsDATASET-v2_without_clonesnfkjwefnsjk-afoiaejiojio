//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // Duration in seconds
} TrafficLight;

TrafficLight trafficLight;

void handle_sigint(int sig) {
    printf("\nTraffic Light Controller terminated. Cleanup and exit.\n");
    exit(0);
}

void setup_signal_handler() {
    struct sigaction sigIntHandler;
    sigIntHandler.sa_handler = handle_sigint;
    sigemptyset(&sigIntHandler.sa_mask);
    sigIntHandler.sa_flags = 0;

    if (sigaction(SIGINT, &sigIntHandler, NULL) < 0) {
        perror("Failed to set signal handler");
        exit(EXIT_FAILURE);
    }
}

void initialize_traffic_light() {
    trafficLight.state = RED; // Starting with RED
    trafficLight.duration = 10; // 10 seconds
}

void display_traffic_light() {
    switch (trafficLight.state) {
        case RED:
            printf("\033[0;31mRed Light ON\033[0m\n");
            break;
        case GREEN:
            printf("\033[0;32mGreen Light ON\033[0m\n");
            break;
        case YELLOW:
            printf("\033[0;33mYellow Light ON\033[0m\n");
            break;
        default:
            break;
    }
}

void change_traffic_light() {
    switch (trafficLight.state) {
        case RED:
            trafficLight.state = GREEN;
            trafficLight.duration = 15; // Green for 15 seconds
            break;
        case GREEN:
            trafficLight.state = YELLOW;
            trafficLight.duration = 5; // Yellow for 5 seconds
            break;
        case YELLOW:
            trafficLight.state = RED;
            trafficLight.duration = 10; // Red for 10 seconds
            break;
    }
}

void run_traffic_light_cycle() {
    while (true) {
        display_traffic_light();
        sleep(trafficLight.duration);
        change_traffic_light();
    }
}

int main() {
    setup_signal_handler();
    initialize_traffic_light();
    printf("Traffic Light Controller started...\n");

    run_traffic_light_cycle();

    return 0;
}