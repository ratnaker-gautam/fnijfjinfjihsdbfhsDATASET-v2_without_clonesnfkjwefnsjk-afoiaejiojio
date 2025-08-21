//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep()
#include <signal.h>

#define RED 0
#define GREEN 1
#define YELLOW 2

// Function prototypes
void handle_sigint(int sig);
void traffic_light_controller();
void display_light(int light);
void set_light(int light);

// Global variables
volatile sig_atomic_t running = 1;

int main() {
    // Set up SIGINT (Ctrl+C) signal handling
    signal(SIGINT, handle_sigint);

    // Start the traffic light controller
    printf("Starting Traffic Light Controller...\n");
    traffic_light_controller();

    return 0;
}

// Signal handler to stop the program gracefully
void handle_sigint(int sig) {
    running = 0;
    printf("\nTraffic Light Controller stopped.\n");
}

// Traffic light controller function
void traffic_light_controller() {
    int light = RED; // Initial state is RED
    int timer = 0;

    while (running) {
        switch (light) {
            case RED:
                set_light(RED);
                timer = 5; // Red light for 5 seconds
                break;
            case GREEN:
                set_light(GREEN);
                timer = 10; // Green light for 10 seconds
                break;
            case YELLOW:
                set_light(YELLOW);
                timer = 3; // Yellow light for 3 seconds
                break;
        }

        display_light(light);
        sleep(timer); // Wait for the duration of the light state
        light = (light + 1) % 3; // Cycle through RED, GREEN, YELLOW
    }
}

// Function to display the current light status
void display_light(int light) {
    switch (light) {
        case RED:
            printf("RED light is ON\n");
            break;
        case GREEN:
            printf("GREEN light is ON\n");
            break;
        case YELLOW:
            printf("YELLOW light is ON\n");
            break;
        default:
            printf("Invalid light\n");
            break;
    }
}

// Function to simulate setting the traffic light (can be extended for real implementation)
void set_light(int light) {
    // Here you could interface with hardware in a real implementation
    // For now, we just print out the action
    switch (light) {
        case RED:
            printf("Setting traffic light to RED\n");
            break;
        case GREEN:
            printf("Setting traffic light to GREEN\n");
            break;
        case YELLOW:
            printf("Setting traffic light to YELLOW\n");
            break;
        default:
            printf("Invalid light setting\n");
            break;
    }
}