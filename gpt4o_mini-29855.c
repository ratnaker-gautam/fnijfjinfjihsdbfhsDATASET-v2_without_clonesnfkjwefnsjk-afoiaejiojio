//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 256

typedef struct Drone {
    int altitude;
    int x;
    int y;
    int photo_mode;
} Drone;

// Function prototypes
void takeoff(Drone *drone);
void land(Drone *drone);
void move(Drone *drone, const char *direction);
void toggle_photo_mode(Drone *drone);
void report_status(const Drone *drone);

int main() {
    Drone myDrone = {0, 0, 0, 0}; // Initialize the drone at ground level, starting at (0,0)
    char command[MAX_COMMAND_LENGTH];

    printf("Welcome to the Drone Remote Control Interface!\n");
    printf("Commands: takeoff, land, move [direction], toggle_photo, status, exit\n");

    while (1) {
        printf("\nEnter a command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        
        // Remove trailing newline
        command[strcspn(command, "\n")] = 0;

        if (strncmp(command, "takeoff", 8) == 0) {
            takeoff(&myDrone);
        } else if (strncmp(command, "land", 4) == 0) {
            land(&myDrone);
        } else if (strncmp(command, "move ", 5) == 0) {
            move(&myDrone, command + 5);
        } else if (strncmp(command, "toggle_photo", 12) == 0) {
            toggle_photo_mode(&myDrone);
        } else if (strncmp(command, "status", 6) == 0) {
            report_status(&myDrone);
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Goodbye, safe flying!\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}

void takeoff(Drone *drone) {
    if (drone->altitude == 0) {
        drone->altitude += 100;  // Decimals of altitude per takeoff for simplicity
        printf("Drone has taken off! Altitude: %d\n", drone->altitude);
    } else {
        printf("Drone is already flying at an altitude of %d.\n", drone->altitude);
    }
}

void land(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude = 0;
        printf("Drone has landed safely!\n");
    } else {
        printf("Drone is already on the ground.\n");
    }
}

void move(Drone *drone, const char *direction) {
    if (drone->altitude > 0) {
        if (strcmp(direction, "up") == 0) {
            drone->y += 10;
            printf("Drone moved up to (x: %d, y: %d)\n", drone->x, drone->y);
        } else if (strcmp(direction, "down") == 0) {
            drone->y -= 10;
            printf("Drone moved down to (x: %d, y: %d)\n", drone->x, drone->y);
        } else if (strcmp(direction, "left") == 0) {
            drone->x -= 10;
            printf("Drone moved left to (x: %d, y: %d)\n", drone->x, drone->y);
        } else if (strcmp(direction, "right") == 0) {
            drone->x += 10;
            printf("Drone moved right to (x: %d, y: %d)\n", drone->x, drone->y);
        } else {
            printf("Unknown direction: %s. Use up, down, left, or right.\n", direction);
        }
    } else {
        printf("Drone is on the ground. Please take off before moving.\n");
    }
}

void toggle_photo_mode(Drone *drone) {
    drone->photo_mode = !drone->photo_mode;
    if (drone->photo_mode) {
        printf("Photo mode activated! Smile for the camera!\n");
    } else {
        printf("Photo mode deactivated. No more pictures for now.\n");
    }
}

void report_status(const Drone *drone) {
    printf("Current Drone Status:\n");
    printf("Altitude: %d\n", drone->altitude);
    printf("Position: (x: %d, y: %d)\n", drone->x, drone->y);
    printf("Photo Mode: %s\n", drone->photo_mode ? "Active" : "Inactive");
}