//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

// Define drone operation states
typedef enum {
    HOVERING,
    MOVING_UP,
    MOVING_DOWN,
    MOVING_LEFT,
    MOVING_RIGHT,
    LANDING,
    TAKING_OFF,
    EMERGENCY_STOP
} DroneState;

// Global variables
DroneState currentState = HOVERING;
int running = 1;

// Function declarations
void printInstructions();
void changeState(DroneState newState);
void handleSigint(int sig);

// Main function
int main(void) {
    // Register signal handler
    signal(SIGINT, handleSigint);
    
    // Display instructions
    printInstructions();
    
    // Main control loop
    while (running) {
        char command[50];
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        
        // Process command
        if (strncmp(command, "takeoff", 8) == 0) {
            changeState(TAKING_OFF);
        } else if (strncmp(command, "land", 4) == 0) {
            changeState(LANDING);
        } else if (strncmp(command, "up", 2) == 0) {
            changeState(MOVING_UP);
        } else if (strncmp(command, "down", 4) == 0) {
            changeState(MOVING_DOWN);
        } else if (strncmp(command, "left", 4) == 0) {
            changeState(MOVING_LEFT);
        } else if (strncmp(command, "right", 5) == 0) {
            changeState(MOVING_RIGHT);
        } else if (strncmp(command, "hover", 5) == 0) {
            changeState(HOVERING);
        } else if (strncmp(command, "stop", 4) == 0) {
            changeState(EMERGENCY_STOP);
        } else {
            printf("Unknown command: %s", command);
        }
        
        // Simulate a sleep to avoid rapid iteration
        sleep(1);
    }
    
    // Graceful exit
    printf("\nShutting down the drone control system...\n");
    return 0;
}

// Function to print instructions to the user
void printInstructions() {
    printf("Drone Remote Control Instructions:\n");
    printf("  takeoff  - Command the drone to take off.\n");
    printf("  land     - Command the drone to land.\n");
    printf("  up       - Move the drone upwards.\n");
    printf("  down     - Move the drone downwards.\n");
    printf("  left     - Move the drone to the left.\n");
    printf("  right    - Move the drone to the right.\n");
    printf("  hover    - Keep the drone in a hovering state.\n");
    printf("  stop     - Emergency stop the drone.\n");
    printf("  exit     - Exit the control program (CTRL+C)\n");
}

// Function to change the drone's state based on user input
void changeState(DroneState newState) {
    static const char *stateNames[] = {
        "Hovering",
        "Moving Up",
        "Moving Down",
        "Moving Left",
        "Moving Right",
        "Landing",
        "Taking Off",
        "Emergency Stop"
    };

    // Display the current operation
    currentState = newState;
    printf("Drone is now: %s\n", stateNames[currentState]);
    
    // Placeholder for more complex behavior
    switch (currentState) {
        case TAKING_OFF:
            sleep(2); // Simulate time taken to take off
            break;
        case LANDING:
            sleep(2); // Simulate time taken to land
            break;
        case MOVING_UP:
            sleep(1);
            break;
        case MOVING_DOWN:
            sleep(1);
            break;
        case MOVING_LEFT:
            sleep(1);
            break;
        case MOVING_RIGHT:
            sleep(1);
            break;
        case EMERGENCY_STOP:
            running = 0; // End the program
            break;
        default:
            break;
    }
}

// Signal handler to catch Ctrl+C interruptions
void handleSigint(int sig) {
    printf("\nReceived SIGINT (Ctrl+C). Stopping the drone...\n");
    changeState(EMERGENCY_STOP);
}