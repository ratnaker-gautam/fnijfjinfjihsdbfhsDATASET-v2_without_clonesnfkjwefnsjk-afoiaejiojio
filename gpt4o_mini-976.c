//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ROOMS 5

typedef struct {
    char name[30];
    int isCollected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a damp and dark room. A flickering torch on the wall barely illuminates a door to the north.");
    rooms[0].itemCount = 0;

    strcpy(rooms[1].description, "You find yourself in a dusty library, filled with towering shelves of ancient books. There’s a strange aura here.");
    rooms[1].itemCount = 0;

    strcpy(rooms[2].description, "This room smells of moldy food. You see a trapdoor on the floor, leading down to who knows where.");
    rooms[2].itemCount = 0;

    strcpy(rooms[3].description, "You have entered a treasure chamber! Gold coins litter the ground, and a magnificent chest sits in the corner.");
    rooms[3].itemCount = 0;

    strcpy(rooms[4].description, "A secret passage leads deeper into darkness. You can hear whispers calling you.");
    rooms[4].itemCount = 0;
}

void displayRoom(Room room) {
    printf("\n--- You are in: ---\n");
    printf("%s\n", room.description);
    if (room.itemCount > 0) {
        printf("Items in this room:\n");
        for (int i = 0; i < room.itemCount; i++) {
            if (!room.items[i].isCollected) {
                printf("- %s\n", room.items[i].name);
            }
        }
    }
}

void getInput(char *input) {
    printf("\nWhat do you want to do? ");
    fgets(input, 100, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

int main() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);

    strcpy(rooms[0].items[0].name, "Ancient Map");
    rooms[0].itemCount++;
    strcpy(rooms[1].items[0].name, "Spellbook");
    rooms[1].itemCount++;
    strcpy(rooms[2].items[0].name, "Old Ration");
    rooms[2].itemCount++;
    strcpy(rooms[3].items[0].name, "Golden Key");
    rooms[3].itemCount++;
    strcpy(rooms[4].items[0].name, "Dragon Scale");
    rooms[4].itemCount++;

    char input[100];
    int currentRoom = 0;
    int treasureFound = 0;

    printf("Welcome to the Dungeon Adventure!\n");
    printf("Your goal is to explore the dungeon and find the treasure!\n\n");

    while (1) {
        displayRoom(rooms[currentRoom]);

        if (currentRoom == 3 && !treasureFound) {
            printf("Congratulations! You've found the treasure!\n");
            treasureFound = 1;
        }

        getInput(input);
        
        if (strcmp(input, "go north") == 0 && currentRoom < MAX_ROOMS - 1) {
            currentRoom++;
        } else if (strcmp(input, "go south") == 0 && currentRoom > 0) {
            currentRoom--;
        } else if (strcmp(input, "take item") == 0 && rooms[currentRoom].itemCount > 0) {
            rooms[currentRoom].items[0].isCollected = 1; // Collect the first item as an example
            printf("You took the item!\n");
        } else if (strcmp(input, "look around") == 0) {
            displayRoom(rooms[currentRoom]);
        } else if (strcmp(input, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } else {
            printf("I didn't understand that. Try 'go north', 'go south', 'take item', or 'exit'.\n");
        }
        
        if (treasureFound) {
            printf("You can celebrate your victory or just exit the game.\n");
        }
    }
    
    return 0;
}