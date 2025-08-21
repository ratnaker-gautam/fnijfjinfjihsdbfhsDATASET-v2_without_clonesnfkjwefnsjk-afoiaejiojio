//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} TrafficLightState;

TrafficLightState current_state = OFF;
int running = 1;

// Function to change the traffic light state
void change_state() {
    switch (current_state) {
        case OFF:
            current_state = RED;
            printf("Traffic Light is now RED\n");
            break;
        case RED:
            current_state = GREEN;
            printf("Traffic Light is now GREEN\n");
            break;
        case GREEN:
            current_state = YELLOW;
            printf("Traffic Light is now YELLOW\n");
            break;
        case YELLOW:
            current_state = RED;
            printf("Traffic Light is now RED\n");
            break;
    }
}

// Signal handler to gracefully exit the program
void signal_handler(int signo) {
    if (signo == SIGINT) {
        running = 0;
        printf("\nExiting Traffic Light Controller...\n");
    }
}

// Function to simulate the traffic light operation
void run_traffic_light() {
    while (running) {
        switch (current_state) {
            case RED:
                sleep(5); // RED for 5 seconds
                change_state();
                break;
            case GREEN:
                sleep(5); // GREEN for 5 seconds
                change_state();
                break;
            case YELLOW:
                sleep(2); // YELLOW for 2 seconds
                change_state();
                break;
            case OFF:
                // This should not happen during normal operation
                break;
        }
    }
}

int main() {
    printf("Welcome to the Traffic Light Controller!\n");
    
    // Set up signal handling
    signal(SIGINT, signal_handler);

    // Start the traffic light in OFF state
    current_state = OFF;
    change_state();

    // Run the traffic light controller
    run_traffic_light();

    // Cleanup and exit
    printf("Traffic Light Controller has stopped.\n");
    return 0;
}