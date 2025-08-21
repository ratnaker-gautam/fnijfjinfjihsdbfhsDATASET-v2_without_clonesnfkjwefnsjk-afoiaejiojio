//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LEN 100

int main() {
    // Initial variables
    char input[MAX_INPUT_LEN];
    char choice[MAX_INPUT_LEN];
    int current_location = 0;
    int next_location = 0;
    int inventory_size = 0;
    int inventory[10];
    
    // Header file for the game
    const char* intro = "You are Sherlock Holmes, the world's greatest detective. A mysterious case has come to your attention and you are on your way to investigate.\n";
    const char* game_over = "Game Over\n";
    const char* inventory_text = "Inventory: ";
    const char* player_location = "Location: ";
    
    // Print intro
    printf("%s\n", intro);

    // Main game loop
    while (1) {
        // Get input
        printf("What would you like to do? ");
        fgets(input, MAX_INPUT_LEN, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove trailing newline

        // Check for quit
        if (strcmp(input, "quit") == 0) {
            printf("%s\n", game_over);
            break;
        }

        // Check for inventory command
        if (strstr(input, "inventory")!= NULL) {
            printf("%s%s", inventory_text, inventory_text);
            for (int i = 0; i < inventory_size; i++) {
                printf(" %d", inventory[i]);
            }
            printf("\n");
        }

        // Check for move command
        if (strstr(input, "move")!= NULL) {
            char* move_command = strtok(input, " ");
            char* move_location = strtok(NULL, " ");

            // Check if valid location
            if (strcmp(move_command, "east") == 0 && strcmp(move_location, "hallway") == 0) {
                current_location = 1;
            } else if (strcmp(move_command, "west") == 0 && strcmp(move_location, "room") == 0) {
                current_location = 2;
            } else if (strcmp(move_command, "north") == 0 && strcmp(move_location, "corridor") == 0) {
                current_location = 3;
            } else if (strcmp(move_command, "south") == 0 && strcmp(move_location, "library") == 0) {
                current_location = 4;
            } else {
                printf("Invalid location.\n");
                continue;
            }

            // Check if valid move
            if (current_location == 1) {
                if (strcmp(move_location, "hallway") == 0 || strcmp(move_location, "room") == 0 || strcmp(move_location, "corridor") == 0) {
                    next_location = current_location;
                } else {
                    printf("Invalid move.\n");
                    continue;
                }
            } else if (current_location == 2) {
                if (strcmp(move_location, "room") == 0 || strcmp(move_location, "corridor") == 0 || strcmp(move_location, "library") == 0) {
                    next_location = current_location;
                } else {
                    printf("Invalid move.\n");
                    continue;
                }
            } else if (current_location == 3) {
                if (strcmp(move_location, "hallway") == 0 || strcmp(move_location, "room") == 0 || strcmp(move_location, "library") == 0) {
                    next_location = current_location;
                } else {
                    printf("Invalid move.\n");
                    continue;
                }
            } else if (current_location == 4) {
                if (strcmp(move_location, "room") == 0 || strcmp(move_location, "corridor") == 0 || strcmp(move_location, "hallway") == 0) {
                    next_location = current_location;
                } else {
                    printf("Invalid move.\n");
                    continue;
                }
            } else {
                printf("Invalid move.\n");
                continue;
            }

            // Print location change
            printf("%s%s%s\n", player_location, current_location? " -> " : " ", next_location? " -> " : " ");
        }

        // Print inventory
        if (current_location == 1) {
            if (strcmp(choice, "east") == 0 && strcmp(inventory[0], "case") == 0 && strcmp(inventory[1], "note") == 0 && strcmp(inventory[2], "pistol") == 0 && strcmp(inventory[3], "key") == 0 && strcmp(inventory[4], "pipe") == 0) {
                next_location = 2;
            }
        } else if (current_location == 2) {
            if (strcmp(choice, "west") == 0 && strcmp(inventory[0], "case") == 0 && strcmp(inventory[1], "note") == 0 && strcmp(inventory[2], "pistol") == 0 && strcmp(inventory[3], "key") == 0 && strcmp(inventory[4], "pipe") == 0) {
                next_location = 3;
            }
        } else if (current_location == 3) {
            if (strcmp(choice, "north") == 0 && strcmp(inventory[0], "case") == 0 && strcmp(inventory[1], "note") == 0 && strcmp(inventory[2], "pistol") == 0 && strcmp(inventory[3], "key") == 0 && strcmp(inventory[4], "pipe") == 0) {
                next_location = 4;
            }
        } else if (current_location == 4) {
            if (strcmp(choice, "south") == 0 && strcmp(inventory[0], "case") == 0 && strcmp(inventory[1], "note") == 0 && strcmp(inventory[2], "pistol") == 0 && strcmp(inventory[3], "key") == 0 && strcmp(inventory[4], "pipe") == 0) {
                next_location = 1;
            }
        } else {
            printf("Invalid move.\n");
            continue;
        }

        // Print location change
        printf("%s%s%s\n", player_location, current_location? " -> " : " ", next_location? " -> " : " ");
    }

    // Print game over
    printf("%s\n", game_over);

    return 0;
}