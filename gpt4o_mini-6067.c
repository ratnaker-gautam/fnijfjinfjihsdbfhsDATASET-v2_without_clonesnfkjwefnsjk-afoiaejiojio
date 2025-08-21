//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define GRID_SIZE 10

// Structure to hold the position of the RCV
typedef struct {
    int x;
    int y;
} Position;

// Structure to hold the RCV's attributes and state
typedef struct {
    Position pos;
    char name[20];
} RemoteControlVehicle;

// Function to initialize the RCV
void initializeRCV(RemoteControlVehicle *rcv, const char *name, int startX, int startY) {
    strncpy(rcv->name, name, sizeof(rcv->name) - 1);
    rcv->name[sizeof(rcv->name) - 1] = '\0'; // Ensuring null termination
    rcv->pos.x = startX;
    rcv->pos.y = startY;
}

// Function to display the grid and the RCV's position
void displayGrid(RemoteControlVehicle rcv) {
    system("clear"); // Clear the console for a better visualization
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == rcv.pos.y && j == rcv.pos.x) {
                printf("%s ", rcv.name); // Display RCV at its position
            } else {
                printf(". "); // Empty space
            }
        }
        printf("\n");
    }
}

// Function to move the RCV based on user input
void moveRCV(RemoteControlVehicle *rcv) {
    char command;
    printf("Enter command (w/a/s/d to move, q to quit): ");
    scanf(" %c", &command);

    switch (command) {
        case 'w': // Move up
            if (rcv->pos.y > 0) rcv->pos.y--;
            break;
        case 's': // Move down
            if (rcv->pos.y < GRID_SIZE - 1) rcv->pos.y++;
            break;
        case 'a': // Move left
            if (rcv->pos.x > 0) rcv->pos.x--;
            break;
        case 'd': // Move right
            if (rcv->pos.x < GRID_SIZE - 1) rcv->pos.x++;
            break;
        case 'q': // Quit
            printf("Exiting simulation. Bye!\n");
            exit(0); // Exit the program
        default:
            printf("Invalid command. Use w/a/s/d to move and q to quit.\n");
            break;
    }
}

// Main function
int main() {
    RemoteControlVehicle myRCV;
    initializeRCV(&myRCV, "RCV", 0, 0); // Initialize RCV at start position (0, 0)

    while (1) {
        displayGrid(myRCV); // Display the current state of the grid
        moveRCV(&myRCV); // Get and process the user's input for movement
        usleep(200000); // Pause for a short duration for better interaction
    }

    return 0; // Successful termination
}