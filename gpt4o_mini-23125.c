//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100

void showInstructions() {
    printf("Welcome to the Zenith Fleet Drone Remote Control!\n");
    printf("Please use the following commands to control your drone:\n");
    printf("  - up        : Ascend\n");
    printf("  - down      : Descend\n");
    printf("  - left      : Rotate left\n");
    printf("  - right     : Rotate right\n");
    printf("  - forward    : Move forward\n");
    printf("  - backward   : Move backward\n");
    printf("  - land      : Land the drone\n");
    printf("  - status    : Check drone status\n");
    printf("  - exit      : Exit the control program\n");
}

void moveDrone(const char *command) {
    if (strcmp(command, "up") == 0) {
        printf("The drone ascends higher into the sky.\n");
    } else if (strcmp(command, "down") == 0) {
        printf("The drone descends, floating gently to the ground.\n");
    } else if (strcmp(command, "left") == 0) {
        printf("The drone rotates left gracefully.\n");
    } else if (strcmp(command, "right") == 0) {
        printf("The drone rotates right smoothly.\n");
    } else if (strcmp(command, "forward") == 0) {
        printf("The drone glides forward through the air.\n");
    } else if (strcmp(command, "backward") == 0) {
        printf("The drone retracts backward, hovering in place.\n");
    } else if (strcmp(command, "land") == 0) {
        printf("The drone is landing softly.\n");
    } else if (strcmp(command, "status") == 0) {
        printf("All systems are go! Battery at 75%.\n");
    } else {
        printf("Unknown command: %s. Please try again.\n", command);
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    showInstructions();

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the control program. Farewell!\n");
            break;
        } else {
            moveDrone(command);
        }

        printf("\n");
    }

    return 0;
}