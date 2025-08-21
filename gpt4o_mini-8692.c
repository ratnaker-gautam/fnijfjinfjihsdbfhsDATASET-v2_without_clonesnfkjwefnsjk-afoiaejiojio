//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length for command inputs
#define MAX_LENGTH 100

// Structure to hold vehicle position
typedef struct {
    int x;
    int y;
} Vehicle;

// Function declarations
void initializeVehicle(Vehicle *v);
void printMenu();
void moveVehicle(Vehicle *v, const char *direction);
void showPosition(Vehicle *v);

int main() {
    Vehicle rcVehicle;
    char command[MAX_LENGTH];
    initializeVehicle(&rcVehicle);

    printf("Surprise! Welcome to the RC Vehicle Simulator!\n");
    
    while (1) {
        printMenu();
        printf("Enter command: ");
        fgets(command, MAX_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the simulator. Goodbye!\n");
            break;
        } else if (strcmp(command, "status") == 0) {
            showPosition(&rcVehicle);
        } else {
            moveVehicle(&rcVehicle, command);
        }
    }
    
    return 0;
}

void initializeVehicle(Vehicle *v) {
    v->x = 0;
    v->y = 0;
}

void printMenu() {
    printf("\n--- RC Vehicle Command Menu ---\n");
    printf("1. up  - Move vehicle up\n");
    printf("2. down - Move vehicle down\n");
    printf("3. left - Move vehicle left\n");
    printf("4. right - Move vehicle right\n");
    printf("5. status - Show current vehicle position\n");
    printf("6. exit - Exit the simulation\n");
}

void moveVehicle(Vehicle *v, const char *direction) {
    if (strcmp(direction, "up") == 0) {
        v->y++;
        printf("The vehicle moved up!\n");
    } else if (strcmp(direction, "down") == 0) {
        v->y--;
        printf("The vehicle moved down!\n");
    } else if (strcmp(direction, "left") == 0) {
        v->x--;
        printf("The vehicle moved left!\n");
    } else if (strcmp(direction, "right") == 0) {
        v->x++;
        printf("The vehicle moved right!\n");
    } else {
        printf("Surprise! Invalid command: %s. Please try again.\n", direction);
    }
}

void showPosition(Vehicle *v) {
    printf("Current vehicle position: (x: %d, y: %d)\n", v->x, v->y);
}