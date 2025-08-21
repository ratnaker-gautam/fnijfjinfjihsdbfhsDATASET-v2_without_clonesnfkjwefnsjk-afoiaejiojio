//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5
#define MAX_NAME_LEN 20
#define MAX_INVENTORY 10

typedef struct {
    char name[MAX_NAME_LEN];
    int value;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    Item inventory[MAX_INVENTORY];
    int itemCount;
} Player;

void initRooms(Room rooms[]);
void initPlayer(Player *player);
void printRoom(Room room);
void getCommand(Player *player, Room *currentRoom);
void takeItem(Player *player, Item item);
void printInventory(Player player);

int main() {
    Room rooms[3];
    Player player;
    Room currentRoom;

    srand(time(NULL));
    initRooms(rooms);
    initPlayer(&player);
    currentRoom = rooms[0];

    printf("Welcome to the Adventure Game!\n");
    printf("You find yourself in a strange place. Can you explore and gather treasures?\n\n");

    while (1) {
        printRoom(currentRoom);
        getCommand(&player, &currentRoom);
    }

    return 0;
}

void initRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dimly lit cave. There are some shiny rocks here.");
    rooms[0].items[0] = (Item){"Shiny Rock", 10};
    rooms[0].itemCount = 1;

    strcpy(rooms[1].description, "You are in a lush forest. There are colorful flowers here.");
    rooms[1].items[0] = (Item){"Flower", 5};
    rooms[1].itemCount = 1;

    strcpy(rooms[2].description, "You are at the edge of a cliff. A beautiful sunset can be seen.");
    rooms[2].items[0] = (Item){"Sunset View", 15};
    rooms[2].itemCount = 1;
}

void initPlayer(Player *player) {
    player->itemCount = 0;
}

void printRoom(Room room) {
    printf("%s\n", room.description);
    if (room.itemCount > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < room.itemCount; i++) {
            printf(" - %s (Value: %d)\n", room.items[i].name, room.items[i].value);
        }
    } else {
        printf("There are no items here.\n");
    }
    printf("\n");
}

void getCommand(Player *player, Room *currentRoom) {
    char command[20];
    printf("What would you like to do? (take/exit): ");
    scanf("%s", command);

    if (strcmp(command, "take") == 0) {
        if (currentRoom->itemCount > 0) {
            takeItem(player, currentRoom->items[0]);
            currentRoom->itemCount--;
            printf("You took the %s.\n", currentRoom->items[0].name);
        } else {
            printf("There are no items to take in this room.\n");
        }
    } else if (strcmp(command, "exit") == 0) {
        printf("Thanks for playing!\n");
        exit(0);
    } else {
        printf("Unknown command. Please try again.\n");
    }

    printInventory(*player);
    printf("\n");
}

void takeItem(Player *player, Item item) {
    if (player->itemCount < MAX_INVENTORY) {
        player->inventory[player->itemCount++] = item;
    } else {
        printf("Your inventory is full! You cannot take more items.\n");
    }
}

void printInventory(Player player) {
    printf("Your inventory contains:\n");
    for (int i = 0; i < player.itemCount; i++) {
        printf(" - %s (Value: %d)\n", player.inventory[i].name, player.inventory[i].value);
    }
    if (player.itemCount == 0) {
        printf("Your inventory is empty.\n");
    }
}