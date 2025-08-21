//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 50

// Function to check if a string is a valid command
int is_valid_command(char *command) {
    // Check if the command is empty
    if (strlen(command) == 0) {
        return 0;
    }

    // Check if the command contains only alphanumeric characters
    for (int i = 0; i < strlen(command); i++) {
        if (!isalnum(command[i])) {
            return 0;
        }
    }

    return 1;
}

// Function to send a command to the drone
void send_command(char *command) {
    printf("Sending command: %s\n", command);
}

// Function to handle user input
void handle_input(char *input) {
    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (int i = 0; i < strlen(input); i++) {
        input[i] = toupper(input[i]);
    }

    // Check if input is a valid command
    if (is_valid_command(input)) {
        send_command(input);
    } else {
        printf("Invalid command.\n");
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        handle_input(input);
    }

    return 0;
}