//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 20

void printInstructions() {
    printf("Drone Remote Control Commands:\n");
    printf("  - 'takeoff' to take off\n");
    printf("  - 'land' to land\n");
    printf("  - 'forward' to move forward\n");
    printf("  - 'backward' to move backward\n");
    printf("  - 'left' to move left\n");
    printf("  - 'right' to move right\n");
    printf("  - 'rotate left' to rotate left\n");
    printf("  - 'rotate right' to rotate right\n");
    printf("  - 'status' to check the current status of the drone\n");
    printf("  - 'exit' to exit the program\n");
}

void takeoff() {
    printf("Drone: Taking off...\n");
    sleep(2);
    printf("Drone: Hovering at 10 meters altitude.\n\n");
}

void land() {
    printf("Drone: Landing...\n");
    sleep(2);
    printf("Drone: Landed safely.\n\n");
}

void moveForward() {
    printf("Drone: Moving forward...\n");
    sleep(2);
    printf("Drone: Moved forward successfully.\n\n");
}

void moveBackward() {
    printf("Drone: Moving backward...\n");
    sleep(2);
    printf("Drone: Moved backward successfully.\n\n");
}

void moveLeft() {
    printf("Drone: Moving left...\n");
    sleep(2);
    printf("Drone: Moved left successfully.\n\n");
}

void moveRight() {
    printf("Drone: Moving right...\n");
    sleep(2);
    printf("Drone: Moved right successfully.\n\n");
}

void rotateLeft() {
    printf("Drone: Rotating left...\n");
    sleep(2);
    printf("Drone: Rotated left successfully.\n\n");
}

void rotateRight() {
    printf("Drone: Rotating right...\n");
    sleep(2);
    printf("Drone: Rotated right successfully.\n\n");
}

void checkStatus() {
    printf("Drone Status: Ready for commands...\n");
    printf("Current Altitude: 10 meters\n");
    printf("Current Battery Level: 80%%\n\n");
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    printInstructions();

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        // Remove trailing newline character
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "takeoff") == 0) {
            takeoff();
        } else if (strcmp(command, "land") == 0) {
            land();
        } else if (strcmp(command, "forward") == 0) {
            moveForward();
        } else if (strcmp(command, "backward") == 0) {
            moveBackward();
        } else if (strcmp(command, "left") == 0) {
            moveLeft();
        } else if (strcmp(command, "right") == 0) {
            moveRight();
        } else if (strcmp(command, "rotate left") == 0) {
            rotateLeft();
        } else if (strcmp(command, "rotate right") == 0) {
            rotateRight();
        } else if (strcmp(command, "status") == 0) {
            checkStatus();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting drone control program...\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n\n");
        }
    }

    return 0;
}