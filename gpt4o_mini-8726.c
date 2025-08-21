//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INVENTORY 5
#define MAX_DESCRIPTION 100
#define MAX_NAME 20
#define MAX_COMMAND 100

typedef struct Item {
    char name[MAX_NAME];
    char description[MAX_DESCRIPTION];
} Item;

typedef struct Room {
    char name[MAX_NAME];
    char description[MAX_DESCRIPTION];
    Item items[MAX_INVENTORY];
    int itemCount;
} Room;

void printRoom(Room room) {
    printf("\nYou are in %s.\n", room.name);
    printf("%s\n", room.description);
    if (room.itemCount > 0) {
        printf("You see:\n");
        for (int i = 0; i < room.itemCount; i++) {
            printf("- %s\n", room.items[i].name);
        }
    }
}

void addItemToInventory(Item item, Item inventory[], int *inventoryCount) {
    if (*inventoryCount < MAX_INVENTORY) {
        inventory[*inventoryCount] = item;
        (*inventoryCount)++;
        printf("You have picked up: %s\n", item.name);
    } else {
        printf("Your inventory is full! You can't carry more items.\n");
    }
}

void lookAround(Room room, Item inventory[], int inventoryCount) {
    printRoom(room);
    printf("\nYour inventory contains:\n");
    if (inventoryCount == 0)
        printf("Nothing.\n");
    else {
        for (int i = 0; i < inventoryCount; i++) {
            printf("- %s\n", inventory[i].name);
        }
    }
}

void executeCommand(char *command, Room *room, Item inventory[], int *inventoryCount) {
    if (strcmp(command, "look") == 0) {
        lookAround(*room, inventory, *inventoryCount);
    } else if (strncmp(command, "take ", 5) == 0) {
        char itemName[MAX_NAME];
        sscanf(command + 5, "%s", itemName);
        for (int i = 0; i < room->itemCount; i++) {
            if (strcmp(room->items[i].name, itemName) == 0) {
                addItemToInventory(room->items[i], inventory, inventoryCount);
                room->items[i] = room->items[--room->itemCount]; // Remove item from room
                return;
            }
        }
        printf("No such item found here.\n");
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    Room room;
    strcpy(room.name, "Mysterious Cave");
    strcpy(room.description, "The cave is dark and damp, with an eerie feeling in the air.");
    
    Item torch = { "Torch", "A rusted old torch that could help light the way." };
    Item stone = { "Stone", "A dull stone that could be used to throw." };

    room.items[0] = torch;
    room.items[1] = stone;
    room.itemCount = 2;

    Item inventory[MAX_INVENTORY];
    int inventoryCount = 0;

    char command[MAX_COMMAND];
    printf("Welcome to the Mysterious Cave Adventure!\n");
    printf("Type 'look' to examine your surroundings.\n");
    printf("Type 'take <item>' to pick up an item.\n");
    
    while (1) {
        printf("\n> ");
        fgets(command, MAX_COMMAND, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline
        if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        }
        executeCommand(command, &room, inventory, &inventoryCount);
    }

    return 0;
}