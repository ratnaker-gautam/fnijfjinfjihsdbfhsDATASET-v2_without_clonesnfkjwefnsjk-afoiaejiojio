//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100

// Function to execute a command
void execute_command(char* command) {
    if (strcasecmp(command, "turn on lights") == 0) {
        printf("Lights turned on.\n");
    } else if (strcasecmp(command, "turn off lights") == 0) {
        printf("Lights turned off.\n");
    } else if (strcasecmp(command, "open blinds") == 0) {
        printf("Blinds opened.\n");
    } else if (strcasecmp(command, "close blinds") == 0) {
        printf("Blinds closed.\n");
    } else if (strcasecmp(command, "lock doors") == 0) {
        printf("Doors locked.\n");
    } else if (strcasecmp(command, "unlock doors") == 0) {
        printf("Doors unlocked.\n");
    } else {
        printf("Invalid command.\n");
    }
}

// Function to process a line of input
void process_input(char* input) {
    // Remove leading/trailing whitespace
    input[strcspn(input, "\r\n")] = '\0';

    // Convert to lowercase
    for (int i = 0; input[i]!= '\0'; i++) {
        input[i] = tolower(input[i]);
    }

    // Execute command
    execute_command(input);
}

// Function to handle user input
void handle_input(char* input) {
    printf("> %s\n", input);
    process_input(input);
}

// Main function
int main() {
    char input[MAX_COMMAND_LENGTH];

    // Prompt for input
    printf("Smart Home Automation System\n");
    printf("Enter commands to control your home.\n");

    // Main loop
    while (1) {
        // Read input
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        // Handle input
        handle_input(input);
    }

    return 0;
}