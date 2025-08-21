//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5

typedef struct {
    char name[30];
    int found;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

void initializeRooms(Room *rooms) {
    strcpy(rooms[0].description, "You are in a dusty foyer. A flickering light bulb hangs above you.");
    rooms[0].itemCount = 0;

    strcpy(rooms[1].description, "You are in a dark library. Books are scattered everywhere.");
    rooms[1].items[0] = (Item) { "Ancient Tome", 0 };
    rooms[1].itemCount = 1;

    strcpy(rooms[2].description, "You are in a dimly lit kitchen. A cold draft blows through.");
    rooms[2].items[0] = (Item) { "Moldy Bread", 0 };
    rooms[2].itemCount = 1;

    strcpy(rooms[3].description, "You are in the eerie cellar. Muffled whispering surrounds you.");
    rooms[3].items[0] = (Item) { "Ghost Lantern", 0 };
    rooms[3].itemCount = 1;

    strcpy(rooms[4].description, "You have entered the master bedroom. A chilling presence fills the air.");
    rooms[4].items[0] = (Item) { "Bloodied Knife", 0 };
    rooms[4].itemCount = 1;
}

void printRoomDescription(Room *room) {
    printf("\n%s\n", room->description);
    for (int i = 0; i < room->itemCount; i++) {
        if (!room->items[i].found) {
            printf("You see a %s here.\n", room->items[i].name);
        }
    }
}

void findItem(Room *room) {
    for (int i = 0; i < room->itemCount; i++) {
        if (!room->items[i].found) {
            room->items[i].found = 1;
            printf("You found: %s!\n", room->items[i].name);
            return;
        }
    }
    printf("There are no more items to find in this room.\n");
}

int main() {
    srand(time(NULL));
    Room rooms[5];
    initializeRooms(rooms);

    int currentRoom = 0;
    int playing = 1;

    printf("Welcome to the Haunted House Simulator!\n");

    while (playing) {
        printRoomDescription(&rooms[currentRoom]);

        char command[30];
        printf("\nWhat would you like to do? (explore/find/exit): ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            currentRoom = rand() % 5;
            printf("You wander into a new room...\n");
        } else if (strcmp(command, "find") == 0) {
            findItem(&rooms[currentRoom]);
        } else if (strcmp(command, "exit") == 0) {
            playing = 0;
            printf("Thank you for playing! Goodbye!\n");
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    return 0;
}