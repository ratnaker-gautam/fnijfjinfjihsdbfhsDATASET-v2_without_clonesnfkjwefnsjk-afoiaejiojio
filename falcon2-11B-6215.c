//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

int main() {
    char playerName[100];
    char instruction[100];
    char choice[100];
    char currentRoom[100];
    int currentRoomIndex = 0;

    // Welcome message
    printf("Welcome to the Text-Based Adventure Game!\n");

    // Get player name
    printf("Please enter your name: ");
    fgets(playerName, sizeof(playerName), stdin);
    playerName[strcspn(playerName, "\n")] = '\0';
    printf("Hello, %s!\n", playerName);

    // Start game
    printf("You find yourself in a dark and mysterious forest.\n");
    printf("What would you like to do?\n");

    // Loop to prompt user for input and execute instructions
    while (1) {
        // Read input from user
        fgets(instruction, sizeof(instruction), stdin);
        instruction[strcspn(instruction, "\n")] = '\0';

        // Process input
        if (strcmp(instruction, "exit") == 0) {
            printf("Goodbye, %s!\n", playerName);
            break;
        } else if (strcmp(instruction, "look") == 0) {
            printf("You see a tree in front of you.\n");
        } else if (strcmp(instruction, "go north") == 0) {
            printf("You walk north and find a cave.\n");
        } else if (strcmp(instruction, "go south") == 0) {
            printf("You walk south and find a river.\n");
        } else {
            printf("I don't understand that command.\n");
        }

        // Update current room
        sprintf(currentRoom, "You are in a %s.", instruction);
        currentRoomIndex = rand() % 3;
        if (currentRoomIndex == 0) {
            sprintf(currentRoom, "You are in a dark and mysterious forest.");
        } else if (currentRoomIndex == 1) {
            sprintf(currentRoom, "You are in a cave.");
        } else if (currentRoomIndex == 2) {
            sprintf(currentRoom, "You are in a river.");
        }

        // Print current room
        printf("%s\n", currentRoom);
    }

    // Cleanup
    return 0;
}