//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int haunted; // 1 if haunted, 0 if not
    char items[MAX_ITEMS][NAME_LENGTH];
    int itemCount;
} Room;

void initializeRooms(Room rooms[]);
void describeRoom(Room room);
int navigateToRoom(Room rooms[], int currentRoom);
void collectItem(Room *room);
void encounterHaunting();

int main() {
    Room rooms[MAX_ROOMS];
    int currentRoom = 0;
    char choice[10];

    srand(time(NULL));
    initializeRooms(rooms);

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You find yourself in a spooky old house...\n");

    while (1) {
        describeRoom(rooms[currentRoom]);

        if (rooms[currentRoom].haunted) {
            encounterHaunting();
        }

        printf("What do you want to do? (explore / collect / quit): ");
        scanf("%s", choice);

        if (strcmp(choice, "explore") == 0) {
            currentRoom = navigateToRoom(rooms, currentRoom);
        } else if (strcmp(choice, "collect") == 0) {
            collectItem(&rooms[currentRoom]);
        } else if (strcmp(choice, "quit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Living Room");
    rooms[0].haunted = rand() % 2; 
    rooms[0].itemCount = 0;

    strcpy(rooms[1].name, "Dining Room");
    rooms[1].haunted = rand() % 2;
    rooms[1].itemCount = 0;

    strcpy(rooms[2].name, "Kitchen");
    rooms[2].haunted = rand() % 2;
    rooms[2].itemCount = 0;

    strcpy(rooms[3].name, "Attic");
    rooms[3].haunted = rand() % 2;
    rooms[3].itemCount = 0;

    strcpy(rooms[4].name, "Basement");
    rooms[4].haunted = rand() % 2;
    rooms[4].itemCount = 0;
}

void describeRoom(Room room) {
    printf("\nYou are in the %s.\n", room.name);
    if (room.haunted) {
        printf("You feel a chill in the air… Be cautious!\n");
    } else {
        printf("The room seems calm and quiet.\n");
    }

    if (room.itemCount > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < room.itemCount; i++) {
            printf("- %s\n", room.items[i]);
        }
    } else {
        printf("There's nothing to collect here.\n");
    }
}

int navigateToRoom(Room rooms[], int currentRoom) {
    int nextRoom = (currentRoom + 1) % MAX_ROOMS;
    printf("You move to the %s...\n", rooms[nextRoom].name);
    return nextRoom;
}

void collectItem(Room *room) {
    if (room->itemCount < MAX_ITEMS) {
        printf("You found a spooky item! What's its name? ");
        scanf("%s", room->items[room->itemCount]);
        room->itemCount++;
        printf("You added an item: %s\n", room->items[room->itemCount - 1]);
    } else {
        printf("You can't carry more items! Drop one before collecting more.\n");
    }
}

void encounterHaunting() {
    const char *hauntings[] = {
        "You hear eerie whispers echoing through the room!",
        "A shadow flits across the corner of your eye!",
        "An object suddenly falls to the ground!",
        "You feel a cold breeze brush past you!",
        "You hear footsteps approaching, but no one is there!",
    };
    int hauntingIndex = rand() % (sizeof(hauntings) / sizeof(hauntings[0]));
    printf("%s\n", hauntings[hauntingIndex]);
}