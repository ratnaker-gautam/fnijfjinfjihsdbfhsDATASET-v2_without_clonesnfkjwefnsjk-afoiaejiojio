//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_HISTORY 10

typedef struct Drone {
    int altitude;
    char direction[10];
} Drone;

void initialize_drone(Drone *drone) {
    drone->altitude = 0;
    strcpy(drone->direction, "hovering");
}

void take_off(Drone *drone) {
    drone->altitude += 10;
    printf("Drone takes off. Altitude: %d meters\n", drone->altitude);
}

void land(Drone *drone) {
    if (drone->altitude <= 0) {
        printf("Drone is already on the ground.\n");
        return;
    }
    drone->altitude -= 10;
    if (drone->altitude < 0) drone->altitude = 0;
    printf("Drone landing. Altitude: %d meters\n", drone->altitude);
}

void move(Drone *drone, const char *new_direction) {
    strncpy(drone->direction, new_direction, sizeof(drone->direction) - 1);
    drone->direction[sizeof(drone->direction) - 1] = '\0'; // Ensure null termination
    printf("Drone moving %s.\n", drone->direction);
}

void display_status(const Drone *drone) {
    printf("Current Status -> Altitude: %d meters, Direction: %s\n", drone->altitude, drone->direction);
}

void show_menu() {
    printf("\nDrone Remote Control\n");
    printf("1. Take Off\n");
    printf("2. Land\n");
    printf("3. Move (North, South, East, West)\n");
    printf("4. Status\n");
    printf("5. Exit\n");
    printf("Enter your command: ");
}

int main() {
    Drone drone;
    initialize_drone(&drone);
    
    char command[MAX_COMMAND_LENGTH];
    char history[MAX_HISTORY][MAX_COMMAND_LENGTH];
    int history_index = 0;

    while (1) {
        show_menu();
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        // Record command history
        if (history_index < MAX_HISTORY) {
            strcpy(history[history_index], command);
            history_index++;
        } else {
            // Shift history
            for (int i = 1; i < MAX_HISTORY; i++) {
                strcpy(history[i - 1], history[i]);
            }
            strcpy(history[MAX_HISTORY - 1], command);
        }

        if (strcmp(command, "1") == 0) {
            take_off(&drone);
        } 
        else if (strcmp(command, "2") == 0) {
            land(&drone);
        } 
        else if (strcmp(command, "3") == 0) {
            char direction[10];
            printf("Enter direction (North, South, East, West): ");
            fgets(direction, sizeof(direction), stdin);
            direction[strcspn(direction, "\n")] = 0; // Remove trailing newline
            move(&drone, direction);
        } 
        else if (strcmp(command, "4") == 0) {
            display_status(&drone);
        } 
        else if (strcmp(command, "5") == 0) {
            printf("Exiting the program...\n");
            break;
        } 
        else {
            printf("Invalid command. Please try again.\n");
        }
    }

    // Show command history
    printf("\nCommand History:\n");
    for (int i = 0; i < history_index; i++) {
        printf("%s\n", history[i]);
    }

    return 0;
}