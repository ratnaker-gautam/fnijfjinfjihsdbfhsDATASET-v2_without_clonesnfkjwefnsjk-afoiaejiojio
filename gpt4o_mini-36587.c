//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_HISTORY 10

// Enumeration for drone status
typedef enum {
    FLYING,
    LANDED,
    HOVERING,
    TAKING_OFF,
    LANDING,
} DroneStatus;

// Drone structure
typedef struct {
    DroneStatus status;
    float altitude;
    float battery;
} Drone;

// Function prototypes
void displayMenu();
void takeOff(Drone* drone);
void land(Drone* drone);
void hover(Drone* drone);
void displayStatus(Drone* drone);
void displayHistory(char history[MAX_HISTORY][MAX_COMMAND_LENGTH], int count);
void addToHistory(char history[MAX_HISTORY][MAX_COMMAND_LENGTH], const char* command, int* count);

int main() {
    Drone myDrone = {LANDED, 0.0, 100.0};
    char command[MAX_COMMAND_LENGTH];
    char commandHistory[MAX_HISTORY][MAX_COMMAND_LENGTH];
    int historyCount = 0;

    printf("Welcome to the Happy Drone Remote Control Program!\n");
    
    while (1) {
        displayMenu();
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        // Handle commands
        if (strcmp(command, "take off") == 0) {
            takeOff(&myDrone);
            addToHistory(commandHistory, command, &historyCount);
        } else if (strcmp(command, "land") == 0) {
            land(&myDrone);
            addToHistory(commandHistory, command, &historyCount);
        } else if (strcmp(command, "hover") == 0) {
            hover(&myDrone);
            addToHistory(commandHistory, command, &historyCount);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&myDrone);
        } else if (strcmp(command, "history") == 0) {
            displayHistory(commandHistory, historyCount);
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for flying with us! Goodbye!\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }

        printf("\n");
    }

    return 0;
}

void displayMenu() {
    printf("#############################\n");
    printf("   Happy Drone Commands:\n");
    printf("   - take off\n");
    printf("   - land\n");
    printf("   - hover\n");
    printf("   - status\n");
    printf("   - history\n");
    printf("   - exit\n");
    printf("#############################\n");
}

void takeOff(Drone* drone) {
    if (drone->status == LANDED) {
        printf("Taking off!\n");
        drone->status = TAKING_OFF;
        usleep(2000000); // Simulate time delay
        drone->status = FLYING;
        drone->altitude = 10.0; // Set initial altitude
        printf("Drone is now flying at %.2f meters!\n", drone->altitude);
    } else {
        printf("Drone cannot take off, it's already flying or hovering!\n");
    }
}

void land(Drone* drone) {
    if (drone->status == FLYING || drone->status == HOVERING) {
        printf("Landing...\n");
        drone->status = LANDING;
        usleep(2000000); // Simulate time delay
        drone->status = LANDED;
        drone->altitude = 0.0; // Reset altitude
        printf("Drone has safely landed!\n");
    } else {
        printf("Drone is already on the ground!\n");
    }
}

void hover(Drone* drone) {
    if (drone->status == FLYING) {
        printf("Hovering in place!\n");
        drone->status = HOVERING;
    } else {
        printf("Drone must be flying to hover!\n");
    }
}

void displayStatus(Drone* drone) {
    printf("Drone Status:\n");
    printf("  - Current Status: ");
    switch (drone->status) {
        case FLYING: printf("Flying\n"); break;
        case LANDED: printf("Landed\n"); break;
        case HOVERING: printf("Hovering\n"); break;
        case TAKING_OFF: printf("Taking Off\n"); break;
        case LANDING: printf("Landing\n"); break;
    }
    printf("  - Altitude: %.2f meters\n", drone->altitude);
    printf("  - Battery Level: %.2f%%\n", drone->battery);
}

void displayHistory(char history[MAX_HISTORY][MAX_COMMAND_LENGTH], int count) {
    printf("Command History:\n");
    for (int i = 0; i < count; i++) {
        printf("  - %s\n", history[i]);
    }
}

void addToHistory(char history[MAX_HISTORY][MAX_COMMAND_LENGTH], const char* command, int* count) {
    if (*count < MAX_HISTORY) {
        strcpy(history[*count], command);
        (*count)++;
    } else {
        // If history is full, shift commands up and add the new one at the end
        for (int i = 1; i < MAX_HISTORY; i++) {
            strcpy(history[i - 1], history[i]);
        }
        strcpy(history[MAX_HISTORY - 1], command);
    }
}