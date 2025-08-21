//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3
#define MAX_EVENTS 5

typedef struct {
    char name[30];
    char description[100];
    int eventId;
} Room;

typedef struct {
    char name[30];
    int collected;
} Item;

typedef struct {
    char eventDescription[100];
} Event;

Room house[MAX_ROOMS];
Item items[MAX_ITEMS];
Event events[MAX_EVENTS];

void initializeData() {
    // Initialize rooms
    strcpy(house[0].name, "Entrance Hall");
    strcpy(house[0].description, "A dimly lit hall with cobwebs hanging from the ceiling.");
    house[0].eventId = 0;

    strcpy(house[1].name, "Library");
    strcpy(house[1].description, "Rows of dusty bookshelves loom over you in this eerie library.");
    house[1].eventId = 1;

    strcpy(house[2].name, "Dining Room");
    strcpy(house[2].description, "The grand dining table is set for a feast, but no one is here.");
    house[2].eventId = 2;

    strcpy(house[3].name, "Attic");
    strcpy(house[3].description, "An old, creaky attic filled with forgotten relics and shadows.");
    house[3].eventId = 3;

    strcpy(house[4].name, "Basement");
    strcpy(house[4].description, "A cold, damp basement full of mysterious noises and darkness.");
    house[4].eventId = 4;

    // Initialize items
    strcpy(items[0].name, "Candlestick");
    items[0].collected = 0;

    strcpy(items[1].name, "Book of Spells");
    items[1].collected = 0;

    strcpy(items[2].name, "Skeleton Key");
    items[2].collected = 0;

    // Initialize events
    strcpy(events[0].eventDescription, "A ghostly figure passes through the hall. You feel a chill.");
    strcpy(events[1].eventDescription, "A book falls off the shelf, landing at your feet.");
    strcpy(events[2].eventDescription, "The dining table suddenly rumbles. A faint voice whispers your name.");
    strcpy(events[3].eventDescription, "You hear laughter echoing from a corner of the attic.");
    strcpy(events[4].eventDescription, "Something pulls your leg in the darkness of the basement!");
}

void exploreRoom(int roomIndex) {
    printf("\nYou are in the %s\n", house[roomIndex].name);
    printf("%s\n", house[roomIndex].description);

    // Random event occurrence
    int eventChance = rand() % 100;
    if (eventChance < 50) { // 50% chance to encounter an event
        printf("Event Triggered: %s\n", events[house[roomIndex].eventId].eventDescription);
    }

    // Item collection logic
    int itemChance = rand() % 100;
    if (itemChance < 30 && !items[roomIndex % MAX_ITEMS].collected) {
        printf("You found a %s!\n", items[roomIndex % MAX_ITEMS].name);
        items[roomIndex % MAX_ITEMS].collected = 1;
    }
}

void printItems() {
    printf("\nItems collected:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].collected) {
            printf("- %s\n", items[i].name);
        }
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    initializeData();

    int currentRoom = 0;
    char command[10];

    printf("Welcome to the Haunted House Simulator!\n");

    while (1) {
        exploreRoom(currentRoom);
        printItems();

        printf("\nChoose your action (next/quit): ");
        scanf("%s", command);

        if (strcmp(command, "next") == 0) {
            currentRoom++;
            if (currentRoom >= MAX_ROOMS) {
                printf("You have explored all the rooms!\n");
                break;
            }
        } 
        else if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } 
        else {
            printf("Invalid command! Please choose 'next' or 'quit'.\n");
        }
    }

    return 0;
}