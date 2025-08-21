//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_ITEMS 5

typedef struct {
    char name[50];
    int isCollectible;
} Item;

typedef struct {
    char description[256];
    Item *items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    char name[50];
    Item *inventory[MAX_ITEMS];
    int inventoryCount;
} Player;

void initializeRoom(Room *room, const char *description) {
    strcpy(room->description, description);
    room->itemCount = 0;
}

void addItemToRoom(Room *room, const char *itemName, int collectible) {
    if (room->itemCount < MAX_ITEMS) {
        Item *newItem = (Item *)malloc(sizeof(Item));
        strcpy(newItem->name, itemName);
        newItem->isCollectible = collectible;
        room->items[room->itemCount++] = newItem;
    }
}

void initializePlayer(Player *player, const char *name) {
    strcpy(player->name, name);
    player->inventoryCount = 0;
}

void addItemToInventory(Player *player, Item *item) {
    if (player->inventoryCount < MAX_ITEMS) {
        player->inventory[player->inventoryCount++] = item;
    }
}

void showInventory(Player *player) {
    printf("Inventory of %s:\n", player->name);
    for (int i = 0; i < player->inventoryCount; i++) {
        printf("- %s\n", player->inventory[i]->name);
    }
}

void showRoomItems(Room *room) {
    if (room->itemCount > 0) {
        printf("Items in the room:\n");
        for (int i = 0; i < room->itemCount; i++) {
            printf("- %s\n", room->items[i]->name);
        }
    } else {
        printf("There are no items in this room.\n");
    }
}

void executeAction(Player *player, Room *room, const char *action, const char *target) {
    if (strcmp(action, "take") == 0) {
        for (int i = 0; i < room->itemCount; i++) {
            if (strcmp(room->items[i]->name, target) == 0 && room->items[i]->isCollectible) {
                printf("%s took the %s.\n", player->name, room->items[i]->name);
                addItemToInventory(player, room->items[i]);
                room->items[i] = room->items[room->itemCount - 1]; // Remove item from the room
                room->itemCount--;
                return;
            }
        }
        printf("You cannot take that item.\n");
    } else if (strcmp(action, "look") == 0) {
        printf("%s\n", room->description);
        showRoomItems(room);
    } else if (strcmp(action, "inventory") == 0) {
        showInventory(player);
    } else {
        printf("Unknown action: %s\n", action);
    }
}

int main() {
    Player player;
    Room room;

    initializePlayer(&player, "Hero");
    initializeRoom(&room, "You find yourself in a dimly lit room, with stone walls and a flickering torch.");

    addItemToRoom(&room, "Old Key", 1);
    addItemToRoom(&room, "Mysterious Potion", 1);
    addItemToRoom(&room, "Dusty Book", 0);

    char input[MAX_INPUT];
    printf("Welcome to the Adventure Game!\n");

    while (1) {
        printf("\n> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        char action[20], target[50];
        sscanf(input, "%s %s", action, target);

        if (strcmp(action, "quit") == 0) {
            printf("Thank you for playing! Goodbye.\n");
            break;
        }

        executeAction(&player, &room, action, target);
    }

    return 0;
}