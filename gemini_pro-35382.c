//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Room descriptions
char *rooms[5] = {
    "You are in a dark forest.",
    "You are in a clearing.",
    "You are in a cave.",
    "You are in a castle.",
    "You are in a dungeon."
};

// Room exits
int exits[5][4] = {
    {1, 2, 3, -1},
    {0, 2, 3, -1},
    {0, 1, 4, -1},
    {0, 1, 2, -1},
    {2, 3, -1, -1}
};

// Item descriptions
char *items[3] = {
    "You found a sword.",
    "You found a shield.",
    "You found a key."
};

// Item locations
int item_locations[3] = {
    1,
    2,
    3
};

// Player inventory
char *inventory[10];
int inventory_size = 0;

// Current room
int current_room = 0;

// Main game loop
int main() {
    // Game loop
    while (1) {
        // Print current room description
        printf("%s\n", rooms[current_room]);

        // Print available exits
        printf("Exits: ");
        for (int i = 0; exits[current_room][i] != -1; i++) {
            printf("%d ", exits[current_room][i]);
        }
        printf("\n");

        // Print inventory
        printf("Inventory: ");
        for (int i = 0; i < inventory_size; i++) {
            printf("%s ", inventory[i]);
        }
        printf("\n");

        // Get player input
        char input[100];
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Parse input
        char *command = strtok(input, " ");
        char *argument = strtok(NULL, " ");

        // Handle commands
        if (!strcmp(command, "go")) {
            int exit = atoi(argument);
            if (exit >= 0 && exit < 4 && exits[current_room][exit] != -1) {
                current_room = exits[current_room][exit];
            } else {
                printf("Invalid exit.\n");
            }
        } else if (!strcmp(command, "take")) {
            int item = atoi(argument);
            if (item >= 0 && item < 3 && item_locations[item] == current_room) {
                inventory[inventory_size] = items[item];
                inventory_size++;
                item_locations[item] = -1;
            } else {
                printf("Invalid item or item not in current room.\n");
            }
        } else if (!strcmp(command, "quit")) {
            return 0;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}