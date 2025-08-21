//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5

typedef struct {
    char *name;
    int found;
} Item;

typedef struct {
    char *description;
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    char *name;
    Room rooms[MAX_ROOMS];
    int roomCount;
    int currentRoom;
} HauntedHouse;

void initializeHouse(HauntedHouse *house) {
    house->name = "The Spooky Mansion";
    house->roomCount = 0;
    house->currentRoom = 0;

    for (int i = 0; i < MAX_ROOMS; i++) {
        house->rooms[i].itemCount = 0;
    }
}

void addRoom(HauntedHouse *house, char *description) {
    if (house->roomCount >= MAX_ROOMS) {
        printf("You can't add more rooms!\n");
        return;
    }

    house->rooms[house->roomCount].description = description;
    house->roomCount++;
}

void addItemToRoom(HauntedHouse *house, int roomIndex, char *itemName) {
    if (roomIndex < 0 || roomIndex >= house->roomCount) {
        printf("Invalid room index!\n");
        return;
    }

    Room *room = &house->rooms[roomIndex];

    if (room->itemCount >= MAX_ITEMS) {
        printf("Room is full, can't add more items!\n");
        return;
    }

    room->items[room->itemCount].name = itemName;
    room->items[room->itemCount].found = 0;
    room->itemCount++;
}

void printCurrentRoom(HauntedHouse *house) {
    Room *currentRoom = &house->rooms[house->currentRoom];
    printf("\nYou are in: %s\n", currentRoom->description);
    
    if (currentRoom->itemCount == 0) {
        printf("This room is empty.\n");
    } else {
        printf("You see:\n");
        for (int i = 0; i < currentRoom->itemCount; i++) {
            printf(" - %s\n", currentRoom->items[i].name);
        }
    }
}

void lookAround(HauntedHouse *house) {
    printf("You look around...\n");
    printCurrentRoom(house);
}

void searchItem(HauntedHouse *house, char *item) {
    Room *currentRoom = &house->rooms[house->currentRoom];
    int found = 0;

    for (int i = 0; i < currentRoom->itemCount; i++) {
        if (currentRoom->items[i].found == 0 && 
            strcmp(currentRoom->items[i].name, item) == 0) {
            currentRoom->items[i].found = 1;
            found = 1;
            printf("You found: %s!\n", item);
            break;
        }
    }

    if (!found) {
        printf("Sorry, you didn't find that item.\n");
    }
}

void moveToRoom(HauntedHouse *house, int roomIndex) {
    if (roomIndex < 0 || roomIndex >= house->roomCount) {
        printf("Can't move to that room!\n");
        return;
    }

    house->currentRoom = roomIndex;
    printf("You move to room: %s\n", house->rooms[roomIndex].description);
}

int main() {
    HauntedHouse house;
    initializeHouse(&house);

    // Adding rooms
    addRoom(&house, "The Dark Hallway");
    addRoom(&house, "The Creepy Library");
    addRoom(&house, "The Ghostly Kitchen");
    addRoom(&house, "The Haunted Ballroom");
    addRoom(&house, "The Spooky Attic");

    // Adding items
    addItemToRoom(&house, 0, "Old Portrait");
    addItemToRoom(&house, 1, "Dusty Book");
    addItemToRoom(&house, 2, "Witch's Broom");
    addItemToRoom(&house, 3, "Broken Mirror");
    addItemToRoom(&house, 4, "Chamber of Secrets");

    int choice = -1;

    while (choice != 0) {
        printf("\n--- %s ---\n", house.name);
        printf("1. Look Around\n");
        printf("2. Search for Item\n");
        printf("3. Move to Room (0-%d)\n", house.roomCount - 1);
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                lookAround(&house);
                break;
            case 2: {
                char item[50];
                printf("Enter item name to search: ");
                scanf("%s", item);
                searchItem(&house, item);
                break;
            }
            case 3: {
                int roomIndex;
                printf("Enter room index to move: ");
                scanf("%d", &roomIndex);
                moveToRoom(&house, roomIndex);
                break;
            }
            case 0:
                printf("Exiting the Haunted House. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}