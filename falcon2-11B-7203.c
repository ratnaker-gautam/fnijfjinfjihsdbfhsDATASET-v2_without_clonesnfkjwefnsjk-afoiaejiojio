//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Declare variables
    char playerName[100];
    char currentRoom[100];
    char direction[100];
    int x, y, z;

    // Prompt the user for their name
    printf("Enter your name: ");
    fgets(playerName, sizeof(playerName), stdin);

    // Welcome the player to the game
    printf("Welcome to the Text-Based Adventure Game, %s!\n", playerName);

    // Start the player in the first room
    strcpy(currentRoom, "start");

    // Main game loop
    while (1) {
        // Print the current room description
        printf("%s\n", currentRoom);

        // Prompt the player for a direction
        printf("What direction would you like to go? (north, south, east, west): ");
        fgets(direction, sizeof(direction), stdin);

        // Validate the player's input
        if (strcmp(direction, "north") == 0) {
            strcpy(currentRoom, "northeast");
        } else if (strcmp(direction, "south") == 0) {
            strcpy(currentRoom, "southwest");
        } else if (strcmp(direction, "east") == 0) {
            strcpy(currentRoom, "southeast");
        } else if (strcmp(direction, "west") == 0) {
            strcpy(currentRoom, "northwest");
        } else {
            printf("Invalid direction. Please try again.\n");
            continue;
        }

        // Print a message indicating the player's movement
        printf("You go %s.\n", direction);

        // Check if the player has reached the end of the game
        if (strcmp(currentRoom, "end") == 0) {
            printf("Congratulations! You have reached the end of the game!\n");
            break;
        }
    }

    // Clean up
    return 0;
}