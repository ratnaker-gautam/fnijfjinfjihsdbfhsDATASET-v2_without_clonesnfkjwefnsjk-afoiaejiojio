//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOM 5
#define MAX_ITEMS 5

typedef struct {
    char name[30];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

Room hauntedHouse[MAX_ROOM];
int currentRoom = 0;

// Function Declarations
void initializeRooms();
void displayRoom();
void collectItem();
void displayItems();
void displayInstructions();

int main() {
    char command[50];
    initializeRooms();
    printf("Welcome to the Haunted House Simulator!\n");
    displayInstructions();

    while (1) {
        displayRoom();
        printf("Enter your command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } else if (strcmp(command, "collect") == 0) {
            collectItem();
        } else if (strcmp(command, "items") == 0) {
            displayItems();
        } else if (strcmp(command, "help") == 0) {
            displayInstructions();
        } else {
            printf("Unknown command! Try again or type 'help' for instructions.\n");
        }
    }

    return 0;
}

void initializeRooms() {
    // Room 1
    strcpy(hauntedHouse[0].description, "You find yourself in a dark hallway. There are cobwebs everywhere.");
    strcpy(hauntedHouse[0].items[0].name, "Candlestick");
    hauntedHouse[0].items[0].collected = 0;
    hauntedHouse[0].itemCount = 1;

    // Room 2
    strcpy(hauntedHouse[1].description, "You enter a dusty old library. Books are scattered everywhere.");
    strcpy(hauntedHouse[1].items[0].name, "Ancient Book");
    hauntedHouse[1].items[0].collected = 0;
    hauntedHouse[1].itemCount = 1;

    // Room 3
    strcpy(hauntedHouse[2].description, "You are in a creepy kitchen. It smells rotten.");
    strcpy(hauntedHouse[2].items[0].name, "Rotten Apple");
    hauntedHouse[2].items[0].collected = 0;
    hauntedHouse[2].itemCount = 1;

    // Room 4
    strcpy(hauntedHouse[3].description, "A chilling breeze flows through a grand dining room.");
    strcpy(hauntedHouse[3].items[0].name, "Silver Spoon");
    hauntedHouse[3].items[0].collected = 0;
    hauntedHouse[3].itemCount = 1;

    // Room 5
    strcpy(hauntedHouse[4].description, "You find yourself in a foreboding bedroom, shadows flicker.");
    strcpy(hauntedHouse[4].items[0].name, "Banshee's Locket");
    hauntedHouse[4].items[0].collected = 0;
    hauntedHouse[4].itemCount = 1;
}

void displayRoom() {
    printf("\n--- Room %d ---\n", currentRoom + 1);
    printf("%s\n", hauntedHouse[currentRoom].description);
    printf("Items available: \n");
    for (int i = 0; i < hauntedHouse[currentRoom].itemCount; i++) {
        if (hauntedHouse[currentRoom].items[i].collected == 0) {
            printf(" - %s\n", hauntedHouse[currentRoom].items[i].name);
        }
    }
}

void collectItem() {
    for (int i = 0; i < hauntedHouse[currentRoom].itemCount; i++) {
        if (hauntedHouse[currentRoom].items[i].collected == 0) {
            hauntedHouse[currentRoom].items[i].collected = 1;
            printf("You have collected the %s!\n", hauntedHouse[currentRoom].items[i].name);
            return;
        }
    }
    printf("No items left to collect in this room.\n");
}

void displayItems() {
    printf("Collected Items:\n");
    for (int i = 0; i < MAX_ROOM; i++) {
        for (int j = 0; j < hauntedHouse[i].itemCount; j++) {
            if (hauntedHouse[i].items[j].collected) {
                printf(" - %s\n", hauntedHouse[i].items[j].name);
            }
        }
    }
}

void displayInstructions() {
    printf("Available commands:\n");
    printf(" - collect: Collect an item from the room.\n");
    printf(" - items: Display collected items.\n");
    printf(" - help: Show instructions again.\n");
    printf(" - exit: Exit the game.\n");
}