//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

// Define drone control commands
#define TAKEOFF "TAKEOFF"
#define LAND "LAND"
#define MOVE_UP "MOVE_UP"
#define MOVE_DOWN "MOVE_DOWN"
#define MOVE_LEFT "MOVE_LEFT"
#define MOVE_RIGHT "MOVE_RIGHT"
#define STATUS "STATUS"
#define EXIT "EXIT"

// Define drone status
int drone_flying = 0;

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("\nShutting down drone control...\n");
        exit(0);
    }
}

// Function to simulate drone operations
void command_drone(char *command) {
    if (strcmp(command, TAKEOFF) == 0) {
        if (!drone_flying) {
            drone_flying = 1;
            printf("Drone ascending into the neon-lit skies...\n");
        } else {
            printf("Drone is already flying through the cybernetic haze.\n");
        }
    } else if (strcmp(command, LAND) == 0) {
        if (drone_flying) {
            drone_flying = 0;
            printf("Drone landing amidst the electric rain...\n");
        } else {
            printf("Drone is already on the ground, waiting...\n");
        }
    } else if (strcmp(command, MOVE_UP) == 0) {
        if (drone_flying) {
            printf("Drone zipping upward through the neon dronescape...\n");
        } else {
            printf("Drone cannot move, it’s grounded!\n");
        }
    } else if (strcmp(command, MOVE_DOWN) == 0) {
        if (drone_flying) {
            printf("Drone diving down like a shadow in the dark...\n");
        } else {
            printf("Drone cannot move, it’s grounded!\n");
        }
    } else if (strcmp(command, MOVE_LEFT) == 0) {
        if (drone_flying) {
            printf("Drone gliding left, weaving through the tube traffic...\n");
        } else {
            printf("Drone cannot move, it’s grounded!\n");
        }
    } else if (strcmp(command, MOVE_RIGHT) == 0) {
        if (drone_flying) {
            printf("Drone darting right, evading regulators...\n");
        } else {
            printf("Drone cannot move, it’s grounded!\n");
        }
    } else if (strcmp(command, STATUS) == 0) {
        if (drone_flying) {
            printf("Drone Status: Flying, ready to capture the skyline!\n");
        } else {
            printf("Drone Status: On the ground, recharge mode active...\n");
        }
    } else if (strcmp(command, EXIT) == 0) {
        printf("Exiting drone control interface...\n");
        exit(0);
    } else {
        printf("Command not recognized, activate holographic HUD for guidance.\n");
    }
}

int main() {
    char command[20];

    // Register signal handler for graceful exit
    signal(SIGINT, signal_handler);

    printf("Welcome to the Drone Control Interface.\n");
    printf("Commands:\n");
    printf("  TAKEOFF\n  LAND\n  MOVE_UP\n  MOVE_DOWN\n  MOVE_LEFT\n  MOVE_RIGHT\n  STATUS\n  EXIT\n");

    while (1) {
        printf("\nEnter command: ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = '\0'; // Remove newline character
            command_drone(command);
        } else {
            printf("Error reading command.\n");
            continue;
        }
    }

    return 0;
}