//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: complete
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// Function to simulate a drone remote control
void drone_control(char* command) {
    int ch = 0;

    // Get the command from the user
    printf("Enter a command: ");
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = '\0'; // Remove the newline character

    // Process the command
    switch (ch = toupper(command[0])) {
        case 'N':
        case 'S':
        case 'E':
        case 'W':
            printf("Moving in the %c direction...\n", ch);
            break;
        case 'L':
        case 'R':
            printf("Turning left or right...\n");
            break;
        case 'B':
            printf("Taking off...\n");
            break;
        case 'D':
            printf("Landing...\n");
            break;
        default:
            printf("Invalid command!\n");
            break;
    }
}

int main() {
    char command[100];

    printf("Welcome to the Drone Remote Control Simulator!\n");
    printf("Type 'help' for a list of available commands.\n");

    // Main loop
    while (1) {
        printf("Enter a command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove the newline character

        // Process the command
        drone_control(command);
    }

    return 0;
}