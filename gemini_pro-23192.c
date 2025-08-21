//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the game world
#define NUM_ROOMS 5
char *room_descriptions[NUM_ROOMS] = {
    "You are in a dark forest. The trees are tall and thick, and the air is damp and cold. You can hear the sound of animals moving in the undergrowth.",
    "You are in a clearing in the forest. The sun is shining and the birds are singing. There is a small stream running through the clearing, and you can see deer grazing in the distance.",
    "You are in a cave. The walls are cold and damp, and the air is thick with the smell of bats. You can hear the sound of water dripping from the ceiling.",
    "You are in a castle. The walls are made of stone, and the floors are covered in tapestries. You can see a large throne room in the distance.",
    "You are in a dungeon. The walls are made of brick, and the floor is covered in straw. You can hear the sound of chains rattling in the distance."
};

// Define the player's inventory
#define MAX_ITEMS 5
char *inventory[MAX_ITEMS] = {0};

// Define the game state
int current_room = 0;
int game_over = 0;

// Function to print the game world
void print_world() {
    printf("%s\n", room_descriptions[current_room]);
    printf("Inventory: ");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i]) {
            printf("%s ", inventory[i]);
        }
    }
    printf("\n");
}

// Function to handle player input
void handle_input() {
    char input[256];
    printf("> ");
    scanf("%s", input);

    if (strcmp(input, "look") == 0) {
        print_world();
    } else if (strcmp(input, "north") == 0) {
        if (current_room == 0) {
            printf("You cannot go north from here.\n");
        } else {
            current_room--;
            print_world();
        }
    } else if (strcmp(input, "south") == 0) {
        if (current_room == NUM_ROOMS - 1) {
            printf("You cannot go south from here.\n");
        } else {
            current_room++;
            print_world();
        }
    } else if (strcmp(input, "take") == 0) {
        printf("What do you want to take? ");
        scanf("%s", input);
        for (int i = 0; i < MAX_ITEMS; i++) {
            if (inventory[i] == NULL) {
                inventory[i] = strdup(input);
                printf("You have taken %s.\n", input);
                break;
            }
        }
    } else if (strcmp(input, "use") == 0) {
        printf("What do you want to use? ");
        scanf("%s", input);
        for (int i = 0; i < MAX_ITEMS; i++) {
            if (inventory[i] && strcmp(inventory[i], input) == 0) {
                printf("You have used %s.\n", input);
                inventory[i] = NULL;
                break;
            }
        }
    } else if (strcmp(input, "quit") == 0) {
        game_over = 1;
    } else {
        printf("I don't understand that command.\n");
    }
}

// Main game loop
int main() {
    print_world();

    while (!game_over) {
        handle_input();
    }

    printf("Thanks for playing!\n");

    return 0;
}