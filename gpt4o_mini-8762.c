//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 15
#define MAX_DRONES 10

typedef struct {
    int id;
    char name[50];
    bool isFlying;
    float altitude;
    float speed;
} Drone;

void initializeDrones(Drone drones[], int count);
void displayDroneStatus(Drone drones[], int count);
void flyDrone(Drone *drone, float altitude, float speed);
void landDrone(Drone *drone);
void printInstructions();
int readCommand(char *command, size_t size);

int main() {
    Drone drones[MAX_DRONES];
    int droneCount = MAX_DRONES;

    initializeDrones(drones, droneCount);
    printInstructions();

    char command[MAX_COMMAND_LENGTH];

    while (true) {
        printf("Enter command: ");
        if (!readCommand(command, sizeof(command))) {
            printf("Error reading command.\n");
            continue;
        }

        if (strcmp(command, "status") == 0) {
            displayDroneStatus(drones, droneCount);
        }
        else if (strncmp(command, "fly", 3) == 0) {
            int id;
            float altitude, speed;

            if (sscanf(command + 4, "%d %f %f", &id, &altitude, &speed) == 3) {
                if (id < 0 || id >= droneCount) {
                    printf("No drone with ID %d.\n", id);
                } else {
                    flyDrone(&drones[id], altitude, speed);
                }
            } else {
                printf("Invalid command format: fly <id> <altitude> <speed>\n");
            }
        }
        else if (strncmp(command, "land", 4) == 0) {
            int id;

            if (sscanf(command + 5, "%d", &id) == 1) {
                if (id < 0 || id >= droneCount) {
                    printf("No drone with ID %d.\n", id);
                } else {
                    landDrone(&drones[id]);
                }
            } else {
                printf("Invalid command format: land <id>\n");
            }
        }
        else if (strcmp(command, "exit") == 0) {
            printf("Exiting the drone control program.\n");
            break;
        } 
        else {
            printf("Unknown command. Try 'status', 'fly <id> <altitude> <speed>', 'land <id>', or 'exit'.\n");
        }
    }

    return 0;
}

void initializeDrones(Drone drones[], int count) {
    for (int i = 0; i < count; i++) {
        drones[i].id = i;
        snprintf(drones[i].name, sizeof(drones[i].name), "Drone-%d", i);
        drones[i].isFlying = false;
        drones[i].altitude = 0.0;
        drones[i].speed = 0.0;
    }
}

void displayDroneStatus(Drone drones[], int count) {
    printf("Current Status of Drones:\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Name: %s, Status: %s, Altitude: %.2f m, Speed: %.2f m/s\n", 
                drones[i].id, drones[i].name, 
                drones[i].isFlying ? "Flying" : "On Ground", 
                drones[i].altitude, drones[i].speed);
    }
}

void flyDrone(Drone *drone, float altitude, float speed) {
    if (drone->isFlying) {
        printf("%s is already flying at %.2f m.\n", drone->name, drone->altitude);
        return;
    }
    drone->isFlying = true;
    drone->altitude = altitude;
    drone->speed = speed;
    printf("%s is now flying at altitude %.2f m with speed %.2f m/s.\n", 
           drone->name, drone->altitude, drone->speed);
}

void landDrone(Drone *drone) {
    if (!drone->isFlying) {
        printf("%s is already on the ground.\n", drone->name);
        return;
    }
    drone->isFlying = false;
    drone->altitude = 0.0;
    drone->speed = 0.0;
    printf("%s has landed safely.\n", drone->name);
}

void printInstructions() {
    printf("Available Commands:\n");
    printf("1. status - Displays the status of all drones.\n");
    printf("2. fly <id> <altitude> <speed> - Makes the specified drone fly.\n");
    printf("3. land <id> - Lands the specified drone.\n");
    printf("4. exit - Exits the program.\n");
}

int readCommand(char *command, size_t size) {
    if (fgets(command, size, stdin) != NULL) {
        // Remove newline character at the end, if it exists
        size_t len = strlen(command);
        if (len > 0 && command[len - 1] == '\n') {
            command[len - 1] = '\0';
        }
        return 1; // Success
    }
    return 0; // Failure
}