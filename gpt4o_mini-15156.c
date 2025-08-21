//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

void print_status(char *location, char *inventory) {
    printf("\nYou are currently in: %s\n", location);
    printf("Your inventory: %s\n", inventory);
}

void explore_room(char *room) {
    if (strcmp(room, "Entrance Hall") == 0) {
        printf("The air is cold, and you feel a chill down your spine. Shadows flicker across the walls. You can go to the Living Room or the Kitchen.\n");
    } else if (strcmp(room, "Living Room") == 0) {
        printf("You see a grand fireplace, but the flames are eerily blue. There's a door leading to the Basement.\n");
    } else if (strcmp(room, "Kitchen") == 0) {
        printf("The kitchen is filled with old, rotten food. A knife hangs ominously on the wall. Doors lead to the Entrance Hall and the Pantry.\n");
    } else if (strcmp(room, "Basement") == 0) {
        printf("Darkness envelopes you. You hear whispers echoing. There's a flickering bulb illuminating a chest and stairs back to the Living Room.\n");
    } else if (strcmp(room, "Pantry") == 0) {
        printf("It's cramped and filled with dusty cans. You can hear a faint sound coming from behind a shelf. Exit to the Kitchen.\n");
    } else {
        printf("You are in a dark room.\n");
    }
}

void take_action(char *action, char *location, char *inventory) {
    if (strcmp(action, "look") == 0) {
        explore_room(location);
    } else if (strcmp(action, "go to Living Room") == 0 && strcmp(location, "Entrance Hall") == 0) {
        strcpy(location, "Living Room");
    } else if (strcmp(action, "go to Kitchen") == 0 && strcmp(location, "Entrance Hall") == 0) {
        strcpy(location, "Kitchen");
    } else if (strcmp(action, "go to Basement") == 0 && strcmp(location, "Living Room") == 0) {
        strcpy(location, "Basement");
    } else if (strcmp(action, "go to Pantry") == 0 && strcmp(location, "Kitchen") == 0) {
        strcpy(location, "Pantry");
    } else if (strcmp(action, "search chest") == 0 && strcmp(location, "Basement") == 0) {
        printf("You opened the chest and found an old, cursed amulet! It whispers secrets of the mansion...\n");
        strcat(inventory, ", Amulet");
    } else if (strcmp(action, "search shelf") == 0 && strcmp(location, "Pantry") == 0) {
        printf("You discovered a hidden passage behind the shelf, leading to a secret room! You can't believe your eyes!\n");
        strcpy(location, "Secret Room");
    } else {
        printf("Action not recognized. Try looking around or moving to another room.\n");
    }
}

int main() {
    char location[MAX_LENGTH] = "Entrance Hall";
    char inventory[MAX_LENGTH] = "";
    char action[MAX_LENGTH];

    printf("WELCOME TO THE HAUNTED MANSION!\n");
    printf("You find yourself trapped in a dark old mansion. Surrounded by mystery and lurking dangers.\n\n");

    while (1) {
        print_status(location, inventory);
        printf("What would you like to do? (Type 'exit' to quit)\n");
        fgets(action, MAX_LENGTH, stdin);
        action[strcspn(action, "\n")] = '\0'; // Remove trailing newline

        if (strcmp(action, "exit") == 0) {
            printf("Escaping the mansion... You feel the ghostly eyes watching you!\n");
            break;
        }

        take_action(action, location, inventory);
    }

    printf("Goodbye!\n");
    return 0;
}