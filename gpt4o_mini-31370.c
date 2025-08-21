//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_PATHS 4
#define MAX_NAME_LENGTH 20
#define MAX_DESCRIPTION_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int itemCount;
    Item items[MAX_ITEMS];
} Room;

typedef struct {
    Room *currentRoom;
    int health;
} Player;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Hall of Mirrors");
    strcpy(rooms[0].description, "A vast hall filled with mirrors, distorting the reflection of reality.");
    rooms[0].itemCount = 2;
    strcpy(rooms[0].items[0].name, "Key");
    strcpy(rooms[0].items[0].description, "A small rusty key that might open something.");
    strcpy(rooms[0].items[1].name, "Map");
    strcpy(rooms[0].items[1].description, "A faded map of the mansion.");

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "Walls lined with books, an air of mystery surrounds.");
    rooms[1].itemCount = 1;
    strcpy(rooms[1].items[0].name, "Book");
    strcpy(rooms[1].items[0].description, "A dusty tome that seems to pulsate with arcane energy.");

    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "A small kitchen with old utensils and a lingering smell of decay.");
    rooms[2].itemCount = 0;

    strcpy(rooms[3].name, "Basement");
    strcpy(rooms[3].description, "A dark, damp place that seems to echo with despair.");
    rooms[3].itemCount = 1;
    strcpy(rooms[3].items[0].name, "Lantern");
    strcpy(rooms[3].items[0].description, "A flickering lantern that can light your way.");
}

void describeRoom(Room *room) {
    printf("\nYou are in: %s\n", room->name);
    printf("%s\n", room->description);
    if (room->itemCount > 0) {
        printf("Items in the room:\n");
        for (int i = 0; i < room->itemCount; i++) {
            printf("- %s: %s\n", room->items[i].name, room->items[i].description);
        }
    } else {
        printf("This room is empty.\n");
    }
}

void takeItem(Player *player, Room *room, char *itemName) {
    for (int i = 0; i < room->itemCount; i++) {
        if (strcmp(room->items[i].name, itemName) == 0) {
            printf("You have taken the %s.\n", itemName);
            room->itemCount--;
            for (int j = i; j < room->itemCount; j++) {
                room->items[j] = room->items[j + 1];
            }
            return;
        }
    }
    printf("No such item in the room!\n");
}

void showHealth(Player *player) {
    printf("Your health: %d\n", player->health);
}

void gameLoop(Player *player, Room rooms[]) {
    char command[50];
    while (player->health > 0) {
        describeRoom(player->currentRoom);
        printf("What do you want to do? ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Strip newline

        if (strncmp(command, "take ", 5) == 0) {
            takeItem(player, player->currentRoom, command + 5);
        } else if (strcmp(command, "health") == 0) {
            showHealth(player);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting game...\n");
            break;
        } else {
            printf("Unknown command.\n");
        }
    }
}

int main() {
    Room rooms[4];
    Player player;
    player.health = 100;
    player.currentRoom = &rooms[0];

    initializeRooms(rooms);
    gameLoop(&player, rooms);

    return 0;
}