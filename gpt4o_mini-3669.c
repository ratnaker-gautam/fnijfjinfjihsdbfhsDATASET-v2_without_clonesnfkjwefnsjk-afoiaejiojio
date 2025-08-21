//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to clear the input buffer
void clear_buffer() {
    while(getchar() != '\n');
}

// Function to handle player's command and provide feedback
void handle_command(const char *command) {
    if (strcmp(command, "look") == 0) {
        printf("You look around and see towering trees and a shimmering river nearby.\n");
    } else if (strcmp(command, "walk") == 0) {
        printf("You take a stroll deeper into the forest, the sounds of nature surround you.\n");
    } else if (strcmp(command, "help") == 0) {
        printf("You can use the following commands:\n");
        printf("- look: To observe your surroundings\n");
        printf("- walk: To explore the forest\n");
        printf("- exit: To leave the forest\n");
    } else if (strcmp(command, "exit") == 0) {
        printf("You bravely decide to leave the mysterious forest. Until next time!\n");
        exit(0);
    } else {
        printf("Oops! '%s' is not a recognized command. Type 'help' for guidance.\n", command);
    }
}

// Function to get and validate the player's command input
void get_command(char *command, size_t size) {
    printf("Enter a command (type 'help' for assistance): ");
    if (fgets(command, size, stdin) == NULL) {
        perror("Error reading command");
        exit(1); // Exit on read error
    }
    
    // Remove the newline character added by fgets
    command[strcspn(command, "\n")] = 0;

    if (strlen(command) == 0) {
        printf("That command is empty. Please try again!\n");
        clear_buffer();
        get_command(command, size); // Recursive call to get a valid input
    }
}

int main() {
    char command[100];

    printf("Welcome to the Enchanted Forest Adventure!\n");
    printf("Prepare yourself for a magical journey. \n");

    while (1) {
        get_command(command, sizeof(command));
        handle_command(command);
    }

    return 0; // This will never be reached as the game runs indefinitely
}