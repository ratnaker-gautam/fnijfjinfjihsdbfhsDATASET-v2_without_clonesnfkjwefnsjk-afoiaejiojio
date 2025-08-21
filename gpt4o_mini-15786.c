//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5
#define MAX_CHAR_LENGTH 20
#define MAX_ACTIONS 3

typedef struct {
    char name[MAX_CHAR_LENGTH];
    char description[MAX_CHAR_LENGTH];
    int hasItem;
} Room;

typedef struct {
    char name[MAX_CHAR_LENGTH];
} Item;

typedef struct {
    Room rooms[MAX_ROOMS];
    Item items[MAX_ITEMS];
    int currentRoom;
} HauntedHouse;

// Function declarations
void initializeHauntedHouse(HauntedHouse *house);
void displayRoomDescription(HauntedHouse *house);
void performAction(HauntedHouse *house, int action);
void printMenu();

int main() {
    HauntedHouse house;
    int action;

    srand(time(NULL)); // Initialize random number generator
    initializeHauntedHouse(&house);

    while (1) {
        displayRoomDescription(&house);
        printMenu();
        printf("Choose an action (0-2): ");
        scanf("%d", &action);

        if (action < 0 || action >= MAX_ACTIONS) {
            printf("Invalid action! Try again.\n");
            continue;
        }

        performAction(&house, action);

        if (house.rooms[house.currentRoom].hasItem) {
            printf("You found an item: %s\n", house.items[house.currentRoom].name);
            house.rooms[house.currentRoom].hasItem = 0; // Remove item after taking
        }

        if (house.currentRoom == MAX_ROOMS - 1) {
            printf("You've explored all the rooms! The haunted house experience ends here.\n");
            break;
        }
    }

    return 0;
}

void initializeHauntedHouse(HauntedHouse *house) {
    strcpy(house->rooms[0].name, "The Entrance Hall");
    strcpy(house->rooms[0].description, "A dimly lit entrance with creaking doors.");
    house->rooms[0].hasItem = 1;

    strcpy(house->rooms[1].name, "The Library");
    strcpy(house->rooms[1].description, "Walls lined with dusty books and cobwebs.");
    house->rooms[1].hasItem = 1;

    strcpy(house->rooms[2].name, "The Kitchen");
    strcpy(house->rooms[2].description, "An eerie silence fills the room as rotten food lies on the table.");
    house->rooms[2].hasItem = 0;

    strcpy(house->rooms[3].name, "The Attic");
    strcpy(house->rooms[3].description, "Old trunks and forgotten toys fill this dusty space.");
    house->rooms[3].hasItem = 1;

    strcpy(house->rooms[4].name, "The Basement");
    strcpy(house->rooms[4].description, "A chilling coldness surrounds the dark, damp cellar.");
    house->rooms[4].hasItem = 0;

    strcpy(house->items[0].name, "Old Key");
    strcpy(house->items[1].name, "Dusty Book");
    strcpy(house->items[2].name, "Moldy Bread");
    strcpy(house->items[3].name, "Broken Toy");
    strcpy(house->items[4].name, "Rusty Hammer");

    house->currentRoom = 0; // Start in the entrance hall
}

void displayRoomDescription(HauntedHouse *house) {
    printf("\nYou are in: %s\n", house->rooms[house->currentRoom].name);
    printf("%s\n", house->rooms[house->currentRoom].description);
}

void performAction(HauntedHouse *house, int action) {
    switch (action) {
        case 0:
            // Move to the next room
            house->currentRoom++;
            if (house->currentRoom >= MAX_ROOMS) {
                house->currentRoom = MAX_ROOMS - 1; // Stay in the last room
            }
            break;
        case 1:
            // Search for an item
            printf("Searching for items...\n");
            break;
        case 2:
            // Quit game
            printf("Exiting the haunted house simulation.\n");
            exit(0);
        default:
            break;
    }
}

void printMenu() {
    printf("Actions Available:\n");
    printf("0: Move to the next room\n");
    printf("1: Search for items\n");
    printf("2: Quit\n");
}