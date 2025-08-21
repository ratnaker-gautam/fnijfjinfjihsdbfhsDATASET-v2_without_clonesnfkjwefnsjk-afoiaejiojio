//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

int main() {
    // Initialize game variables
    int health = 100;
    int gold = 0;
    char currentRoom[100];

    // Initialize current room
    strcpy(currentRoom, "You are in a dark, damp cave.");

    // Loop until game is over
    while (true) {
        // Print current room
        printf("%s\n", currentRoom);

        // Get user input
        char input[100];
        scanf("%s", input);

        // Check user input
        if (strcmp(input, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strcmp(input, "inventory") == 0) {
            // Print inventory
            printf("Inventory:\n");
            printf("Health: %d\n", health);
            printf("Gold: %d\n", gold);
        } else if (strcmp(input, "go north") == 0) {
            // Check if going north is allowed
            if (strcmp(currentRoom, "You are in a dark, damp cave.") == 0) {
                strcpy(currentRoom, "You are in a dimly lit hallway.");
            } else if (strcmp(currentRoom, "You are in a dimly lit hallway.") == 0) {
                strcpy(currentRoom, "You are in a room with a giant treasure chest.");
                gold += 100;
            }
        } else if (strcmp(input, "go south") == 0) {
            // Check if going south is allowed
            if (strcmp(currentRoom, "You are in a dimly lit hallway.") == 0) {
                strcpy(currentRoom, "You are back in the dark, damp cave.");
            } else if (strcmp(currentRoom, "You are in a room with a giant treasure chest.") == 0) {
                strcpy(currentRoom, "You are back in the dimly lit hallway.");
            }
        } else if (strcmp(input, "fight") == 0) {
            // Fight with monsters
            health -= 10;
            printf("You fought with a monster and lost 10 health.\n");
        } else if (strcmp(input, "heal") == 0) {
            // Heal with potion
            health += 10;
            printf("You used a potion and gained 10 health.\n");
        } else {
            // Unknown input
            printf("Unknown input, please try again.\n");
        }
    }

    return 0;
}