//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

// Define traffic light colors
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightColor;

// Structure to hold traffic light configuration
typedef struct {
    int red_duration;
    int green_duration;
    int yellow_duration;
} TrafficLightConfig;

// Global variables
TrafficLightColor current_color;
TrafficLightConfig config;

// Function to print the current traffic light status
void printTrafficLightStatus() {
    switch (current_color) {
        case RED:
            printf("\rTraffic Light: RED (Stop)   ");
            break;
        case GREEN:
            printf("\rTraffic Light: GREEN (Go)   ");
            break;
        case YELLOW:
            printf("\rTraffic Light: YELLOW (Caution) ");
            break;
    }
    fflush(stdout);
}

// Signal handler for interrupt
void handleSignal(int signal) {
    printf("\nTraffic light controller stopped.\n");
    exit(0);
}

// Function to set traffic light configuration
void setTrafficLightConfig(int red, int green, int yellow) {
    config.red_duration = red;
    config.green_duration = green;
    config.yellow_duration = yellow;
}

// Function to cycle through traffic light colors
void cycleTrafficLight() {
    current_color = GREEN;
    printTrafficLightStatus();
    sleep(config.green_duration);

    current_color = YELLOW;
    printTrafficLightStatus();
    sleep(config.yellow_duration);

    current_color = RED;
    printTrafficLightStatus();
    sleep(config.red_duration);
}

int main() {
    // Set up signal handling for graceful termination
    signal(SIGINT, handleSignal);

    // Initialize traffic light configuration
    setTrafficLightConfig(10, 15, 3);  // RED for 10s, GREEN for 15s, YELLOW for 3s

    // Main loop to control traffic light
    while (1) {
        cycleTrafficLight();
    }

    return 0;
}