//GPT-4o-mini DATASET v1.0 Category: Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 100
#define MAX_ITEMS 10

typedef struct {
    char name[30];
    bool collected;
} Item;

typedef struct {
    char description[256];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

Room rooms[3];
int currentRoom = 0;

void initRooms() {
    // Room 1
    strcpy(rooms[0].description, "You are in a dark cave. There is an exit to the north.");
    strcpy(rooms[0].items[0].name, "Shiny Stone");
    rooms[0].items[0].collected = false;
    rooms[0].itemCount = 1;

    // Room 2
    strcpy(rooms[1].description, "You are in a forest clearing. A path leads back to the south.");
    strcpy(rooms[1].items[0].name, "Magic Herb");
    rooms[1].items[0].collected = false;
    rooms[1].itemCount = 1;

    // Room 3
    strcpy(rooms[2].description, "You are standing at the edge of a cliff. A strong wind blows.");
    strcpy(rooms[2].items[0].name, "Mysterious Amulet");
    rooms[2].items[0].collected = false;
    rooms[2].itemCount = 1;
}

void printRoomDescription() {
    printf("%s\n", rooms[currentRoom].description);
    printf("Items in the room:\n");
    
    for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
        if (!rooms[currentRoom].items[i].collected) {
            printf(" - %s\n", rooms[currentRoom].items[i].name);
        }
    }
}

void collectItem(const char *itemName) {
    for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
        if (strcmp(rooms[currentRoom].items[i].name, itemName) == 0 && !rooms[currentRoom].items[i].collected) {
            rooms[currentRoom].items[i].collected = true;
            printf("You have collected: %s\n", itemName);
            return;
        }
    }
    printf("No such item to collect.\n");
}

void move(const char *direction) {
    if (strcmp(direction, "north") == 0 && currentRoom == 0) {
        currentRoom = 1;
    } else if (strcmp(direction, "south") == 0 && currentRoom == 1) {
        currentRoom = 0;
    } else if (strcmp(direction, "south") == 0 && currentRoom == 2) {
        currentRoom = 1;
    } else if (strcmp(direction, "north") == 0 && currentRoom == 1) {
        currentRoom = 2;
    } else {
        printf("You can't go that way!\n");
    }
}

void displayHelp() {
    printf("Commands:\n");
    printf(" - move <direction> (north/south)\n");
    printf(" - collect <item>\n");
    printf(" - help (display this message)\n");
    printf(" - exit (exit the game)\n");
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char command[50];
    char argument[50];

    initRooms();
    
    printf("Welcome to the Adventure Game!\n");
    displayHelp();

    while (true) {
        printRoomDescription();
        printf("What do you want to do? ");
        
        // Using fgets to safely read user input
        if (fgets(input, sizeof(input), stdin) != NULL) {
            sscanf(input, "%49s %49[^\n]", command, argument);
            if (strcmp(command, "exit") == 0) {
                break;
            } else if (strcmp(command, "move") == 0) {
                move(argument);
            } else if (strcmp(command, "collect") == 0) {
                collectItem(argument);
            } else if (strcmp(command, "help") == 0) {
                displayHelp();
            } else {
                printf("Unknown command.\n");
            }
        } else {
            printf("Input error. Please try again.\n");
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}