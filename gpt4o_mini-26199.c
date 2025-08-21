//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function
#include <signal.h> // To handle signals

// Enum to represent the state of the traffic light
typedef enum {
    RED,
    GREEN,
    YELLOW,
    MALFUNCTION
} TrafficLightState;

// Global traffic light state variable
TrafficLightState currentLight = RED;

// Function to print the current state of the traffic light
void printCurrentLight() {
    switch (currentLight) {
        case RED:
            printf("🚦 RED LIGHT - STOP!\n");
            break;
        case GREEN:
            printf("🚦 GREEN LIGHT - GO!\n");
            break;
        case YELLOW:
            printf("🚦 YELLOW LIGHT - PREPARE TO STOP!\n");
            break;
        case MALFUNCTION:
            printf("🚦 MALFUNCTION - SYSTEM FAILURE! PLEASE BE CAUTIOUS!\n");
            break;
    }
}

// Function to switch the traffic light state
void switchTrafficLight() {
    switch (currentLight) {
        case RED:
            currentLight = GREEN;
            break;
        case GREEN:
            currentLight = YELLOW;
            break;
        case YELLOW:
            currentLight = RED;
            break;
        case MALFUNCTION:
            printf("ALERT! MALFUNCTION! HALTING THE SYSTEM!\n");
            exit(1);
    }
}

// Function to simulate traffic light operation
void simulateTrafficLight() {
    while (1) {
        printCurrentLight();
        sleep(3);  // Light stays for 3 seconds
        switchTrafficLight();
        
        // Introduce a random chance of malfunction
        if (rand() % 10 < 2) { // 20% Chance of malfunction
            currentLight = MALFUNCTION;
            printCurrentLight();
            sleep(2); // Stay in malfunction for 2 seconds before exiting
            exit(1);
        }
    }
}

// Signal handler to gracefully exit
void handleSignal(int signal) {
    printf("\n🚨 Exiting system... Thank you for using the Traffic Light Controller!\n");
    exit(0);
}

int main() {
    // Seed the random number generator for unpredictable malfunction
    srand(time(NULL));

    // Setup signal handler
    signal(SIGINT, handleSignal);
    
    // Start the traffic light simulation
    printf("🚦 Starting Traffic Light Controller...\n");
    simulateTrafficLight();

    return 0;
}