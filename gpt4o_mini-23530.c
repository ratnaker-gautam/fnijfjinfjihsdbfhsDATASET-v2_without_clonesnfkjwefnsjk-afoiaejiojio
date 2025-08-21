//GPT-4o-mini DATASET v1.0 Category: Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 4

typedef struct {
    char name[30];
    char description[100];
} Item;

typedef struct {
    char name[30];
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    char name[30];
    int health;
    Room *currentRoom;
} Player;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Entrance");
    strcpy(rooms[0].description, "You are at the entrance of the dungeon.");
    rooms[0].itemCount = 0;

    strcpy(rooms[1].name, "Hallway");
    strcpy(rooms[1].description, "A dark and narrow hallway.");
    rooms[1].itemCount = 0;

    strcpy(rooms[2].name, "Treasure Room");
    strcpy(rooms[2].description, "You see piles of gold and treasure.");
    rooms[2].itemCount = 0;

    strcpy(rooms[3].name, "Monster Lair");
    strcpy(rooms[3].description, "A fierce monster resides here!");
    rooms[3].itemCount = 0;

    // Adding items to specific rooms
    strcpy(rooms[2].items[0].name, "Gold Coin");
    strcpy(rooms[2].items[0].description, "A shiny gold coin shining brightly.");
    rooms[2].itemCount++;

    strcpy(rooms[3].items[0].name, "Sword");
    strcpy(rooms[3].items[0].description, "A sharp sword, perfect for combat.");
    rooms[3].itemCount++;
}

void displayRoomDescription(Room *room) {
    printf("\n=== You are in the %s ===\n", room->name);
    printf("%s\n", room->description);
    if (room->itemCount > 0) {
        printf("Items in this room:\n");
        for (int i = 0; i < room->itemCount; i++) {
            printf(" - %s: %s\n", room->items[i].name, room->items[i].description);
        }
    } else {
        printf("There are no items in this room.\n");
    }
}

void movePlayer(Player *player, Room rooms[], char *direction) {
    if (strcmp(direction, "north") == 0 && player->currentRoom == &rooms[0]) {
        player->currentRoom = &rooms[1];
    } else if (strcmp(direction, "south") == 0 && player->currentRoom == &rooms[1]) {
        player->currentRoom = &rooms[0];
    } else if (strcmp(direction, "east") == 0 && player->currentRoom == &rooms[1]) {
        player->currentRoom = &rooms[2];
    } else if (strcmp(direction, "west") == 0 && player->currentRoom == &rooms[2]) {
        player->currentRoom = &rooms[1];
    } else if (strcmp(direction, "north") == 0 && player->currentRoom == &rooms[1]) {
        player->currentRoom = &rooms[3];
    } else if (strcmp(direction, "south") == 0 && player->currentRoom == &rooms[3]) {
        player->currentRoom = &rooms[1];
    } else {
        printf("You can't go that way.\n");
    }
}

void pickupItem(Player *player, Room *room, const char *itemName) {
    for (int i = 0; i < room->itemCount; i++) {
        if (strcmp(room->items[i].name, itemName) == 0) {
            printf("You picked up a %s.\n", room->items[i].name);
            room->itemCount--;
            for (int j = i; j < room->itemCount; j++) {
                room->items[j] = room->items[j + 1];
            }
            return;
        }
    }
    printf("Item not found in this room.\n");
}

int main() {
    Room rooms[MAX_ROOMS];
    Player player;

    strcpy(player.name, "Adventurer");
    player.health = 100;

    initializeRooms(rooms);
    player.currentRoom = &rooms[0];

    char command[30];
    while (1) {
        displayRoomDescription(player.currentRoom);
        
        printf("\nWhat do you want to do? (move, pickup, quit): ");
        scanf("%s", command);

        if (strcmp(command, "move") == 0) {
            char direction[10];
            printf("Enter direction (north, south, east, west): ");
            scanf("%s", direction);
            movePlayer(&player, rooms, direction);
        } else if (strcmp(command, "pickup") == 0) {
            char itemName[30];
            printf("Enter item name to pickup: ");
            scanf("%s", itemName);
            pickupItem(&player, player.currentRoom, itemName);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}