//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void main() {
    int choice;
    char name[20];
    int health = 100;
    int coins = 0;
    char current_room[20];

    // Initialize the game
    strcpy(current_room, "The Old House");
     coins = 5;
    

    // Main game loop
    while (health > 0) {
        // Display the current room
        printf("You are in: %s\n", current_room);

        // Display your inventory
        printf("Your inventory: %d coins, %s\n", coins, name);

        // Get the player's choice
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        // Process the player's choice
        switch (choice) {
            case 1:
                // Go north
                if (strcmp(current_room, "The Old House") == 0) {
                    strcpy(current_room, "The Forest");
                } else if (strcmp(current_room, "The Forest") == 0) {
                    strcpy(current_room, "The Mountain");
                }
                break;
            case 2:
                // Go south
                if (strcmp(current_room, "The Mountain") == 0) {
                    strcpy(current_room, "The Forest");
                } else if (strcmp(current_room, "The Forest") == 0) {
                    strcpy(current_room, "The Old House");
                }
                break;
            case 3:
                // Go east
                if (strcmp(current_room, "The Old House") == 0) {
                    strcpy(current_room, "The Kitchen");
                } else if (strcmp(current_room, "The Forest") == 0) {
                    strcpy(current_room, "The Garden");
                }
                break;
            case 4:
                // Go west
                if (strcmp(current_room, "The Kitchen") == 0) {
                    strcpy(current_room, "The Old House");
                } else if (strcmp(current_room, "The Garden") == 0) {
                    strcpy(current_room, "The Forest");
                }
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }

        // Check if the player has won or lost
        if (strcmp(current_room, "The Treasure Room") == 0) {
            printf("You have won! Congratulations!\n");
            health = 0;
        } else if (health <= 0) {
            printf("You have lost. Game over.\n");
            health = 0;
        }
    }
    return;
}