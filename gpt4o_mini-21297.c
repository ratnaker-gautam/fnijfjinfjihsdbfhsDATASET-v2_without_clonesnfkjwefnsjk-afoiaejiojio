//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function
#include <signal.h> // For signal handling

// Define traffic lights state
typedef enum {
    RED,
    YELLOW,
    GREEN,
    OFF
} TrafficLightState;

// Function prototypes
void displayTrafficLight(TrafficLightState state);
void signalHandler(int signal);
void runTrafficLightController();
void turnOffTrafficLights();

// Global variable to control the main loop
volatile sig_atomic_t running = 1;

// Main function
int main() {
    // Set up signal handling to gracefully shut down
    signal(SIGINT, signalHandler);

    printf("Traffic Light Controller is starting...\n");
    runTrafficLightController();
    return 0;
}

// Function to handle signals for graceful exit
void signalHandler(int signal) {
    running = 0; // Stop the main loop
}

// Function to simulate traffic light controller
void runTrafficLightController() {
    TrafficLightState currentState = RED;

    while (running) {
        switch (currentState) {
            case RED:
                displayTrafficLight(RED);
                sleep(5); // Wait for 5 seconds
                currentState = GREEN;
                break;
            case GREEN:
                displayTrafficLight(GREEN);
                sleep(5); // Wait for 5 seconds
                currentState = YELLOW;
                break;
            case YELLOW:
                displayTrafficLight(YELLOW);
                sleep(2); // Wait for 2 seconds
                currentState = RED;
                break;
            case OFF:
                turnOffTrafficLights();
                break;
            default:
                printf("Invalid State!\n");
                currentState = OFF;
                break;
        }
    }

    turnOffTrafficLights();
}

// Function to visually display the traffic light states
void displayTrafficLight(TrafficLightState state) {
    printf("\033[H\033[J"); // Clear the screen
    
    if (state == RED) {
        printf("\033[31m     O     \033[0m\n"); // Red
        printf("\033[0m    -|-    \033[0m\n"); // Off
        printf("\033[0m    / \\    \033[0m\n"); // Off
    } else if (state == YELLOW) {
        printf("\033[0m     O     \033[0m\n"); // Off
        printf("\033[33m    -|-    \033[0m\n"); // Yellow
        printf("\033[0m    / \\    \033[0m\n"); // Off
    } else if (state == GREEN) {
        printf("\033[0m     O     \033[0m\n"); // Off
        printf("\033[0m    -|-    \033[0m\n"); // Off
        printf("\033[32m    / \\    \033[0m\n"); // Green
    }

    fflush(stdout); // Flush output to the terminal
}

// Function to turn off all traffic lights
void turnOffTrafficLights() {
    printf("\033[H\033[J"); // Clear the screen
    printf("Traffic Lights are OFF\n");
    printf("\033[0m     O     \033[0m\n"); // Off
    printf("\033[0m    -|-    \033[0m\n"); // Off
    printf("\033[0m    / \\    \033[0m\n"); // Off
    fflush(stdout); // Flush output to the terminal
}