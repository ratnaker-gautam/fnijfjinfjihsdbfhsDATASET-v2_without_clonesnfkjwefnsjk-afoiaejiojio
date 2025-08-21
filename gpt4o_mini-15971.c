//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5

typedef struct {
    char name[30];
    int isHaunted;
    char description[100];
} Room;

typedef struct {
    char name[30];
    char description[100];
} Item;

// Function prototypes
void initializeRooms(Room rooms[]);
void displayRoom(Room room);
void searchRoom(Room room);
void findItem(Room room);

int main() {
    Room hauntedHouse[MAX_ROOMS];
    srand(time(NULL));
    initializeRooms(hauntedHouse);

    int currentRoom = 0;
    char command[30];

    printf("Welcome to the Haunted House Simulator!\n");

    while (1) {
        displayRoom(hauntedHouse[currentRoom]);

        printf("Enter a command (explore/search/quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "quit") == 0) {
            printf("Thank you for visiting the Haunted House. Goodbye!\n");
            break;
        } else if (strcmp(command, "explore") == 0) {
            currentRoom = rand() % MAX_ROOMS;
            printf("\nYou explore to a new room!\n");
        } else if (strcmp(command, "search") == 0) {
            searchRoom(hauntedHouse[currentRoom]);
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}

void initializeRooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(rooms[i].name, "Room %d", i + 1);
        rooms[i].isHaunted = rand() % 2; // 50% chance to be haunted
        sprintf(rooms[i].description, "This is a spooky description of room %d.", i + 1);
    }
}

void displayRoom(Room room) {
    printf("\nYou are in %s.\n", room.name);
    printf("%s\n", room.description);

    if (room.isHaunted) {
        printf("Ooooo! This room is haunted!\n");
    }
}

void searchRoom(Room room) {
    printf("Searching in %s...\n", room.name);
    findItem(room);
}

void findItem(Room room) {
    Item items[MAX_ITEMS] = {
        {"Ghostly Portrait", "A portrait that whispers spooky secrets."},
        {"Cursed Doll", "A doll that tends to move on its own."},
        {"Ancient Book", "A book filled with dark spells."},
        {"Dusty Lantern", "A lantern that flickers mysteriously."},
        {"Mysterious Key", "A key that opens unknown doors."}
    };

    int itemFound = rand() % 2; // 50% chance to find an item

    if (itemFound) {
        Item foundItem = items[rand() % MAX_ITEMS];
        printf("You found a %s: %s\n", foundItem.name, foundItem.description);
    } else {
        printf("You didn't find anything in this room.\n");
    }
}