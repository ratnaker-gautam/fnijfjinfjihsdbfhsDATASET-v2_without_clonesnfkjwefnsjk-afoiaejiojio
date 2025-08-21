//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DESC_LEN 256
#define MAX_ITEMS 10
#define MAX_ACTIONS 5

typedef struct {
    char name[30];
    char description[MAX_DESC_LEN];
} Item;

typedef struct {
    char description[MAX_DESC_LEN];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    int currentRoom;
    Item inventory[MAX_ITEMS];
    int inventoryCount;
} Player;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You find yourself in a dimly lit hallway. Shadows seem to move.");
    rooms[0].itemCount = 0;

    strcpy(rooms[1].description, "You are in a laboratory filled with strange equipment. A door leads out.");
    strcpy(rooms[1].items[0].name, "Strange Key");
    strcpy(rooms[1].items[0].description, "A key that feels unsettling.");
    rooms[1].itemCount = 1;

    strcpy(rooms[2].description, "You've entered the control room. Monitors are flickering erratically.");
    strcpy(rooms[2].items[0].name, "Old Flash Drive");
    strcpy(rooms[2].items[0].description, "A flash drive containing potentially dangerous files.");
    rooms[2].itemCount = 1;

    strcpy(rooms[3].description, "This is the main chamber, and it's too quiet. You feel watched.");
    rooms[3].itemCount = 0;
}

void printRoomDescription(Room room) {
    printf("%s\n", room.description);
    if (room.itemCount > 0) {
        printf("You see:\n");
        for (int i = 0; i < room.itemCount; i++) {
            printf("- %s: %s\n", room.items[i].name, room.items[i].description);
        }
    }
}

void printInventory(Player player) {
    if (player.inventoryCount == 0) {
        printf("Your inventory is empty.\n");
    } else {
        printf("You have:\n");
        for (int i = 0; i < player.inventoryCount; i++) {
            printf("- %s: %s\n", player.inventory[i].name, player.inventory[i].description);
        }
    }
}

void takeItem(Player* player, Room* room, int itemIndex) {
    if (player->inventoryCount < MAX_ITEMS) {
        player->inventory[player->inventoryCount] = room->items[itemIndex];
        player->inventoryCount++;
        printf("You took the %s.\n", room->items[itemIndex].name);
        room->itemCount--;
        for (int i = itemIndex; i < room->itemCount; i++) {
            room->items[i] = room->items[i + 1];
        }
    } else {
        printf("Your inventory is full!\n");
    }
}

void moveToRoom(Player* player, int newRoom) {
    if (newRoom < 0 || newRoom > 3) {
        printf("You cannot move in that direction.\n");
    } else {
        player->currentRoom = newRoom;
        printf("You move to the next room.\n");
    }
}

int main() {
    Room rooms[4];
    Player player = {0, {}, 0};

    initializeRooms(rooms);

    while (1) {
        printf("\n--------------------------------------------------\n");
        printRoomDescription(rooms[player.currentRoom]);
        printInventory(player);

        char action[MAX_DESC_LEN];
        printf("What do you want to do? (move/take/exit): ");
        fgets(action, MAX_DESC_LEN, stdin);
        action[strcspn(action, "\n")] = 0; // Remove newline character

        if (strcmp(action, "exit") == 0) {
            printf("Exiting the game. You're never truly safe!\n");
            break;
        } else if (strcmp(action, "take") == 0) {
            int itemIndex;
            printf("Which item do you want to take? (0 to %d): ", rooms[player.currentRoom].itemCount - 1);
            scanf("%d", &itemIndex);
            getchar(); // Consume newline character
            if (itemIndex >= 0 && itemIndex < rooms[player.currentRoom].itemCount) {
                takeItem(&player, &rooms[player.currentRoom], itemIndex);
            } else {
                printf("Invalid item selection.\n");
            }
        } else if (strcmp(action, "move") == 0) {
            int newRoom;
            printf("Which room do you want to go to? (0 to 3): ");
            scanf("%d", &newRoom);
            getchar(); // Consume newline character
            moveToRoom(&player, newRoom);
        } else {
            printf("Unknown action. The shadows seem to be closing in.\n");
        }

        // Add a paranoia factor: random chance to trigger unease
        if (rand() % 10 < 2) {
            printf("You feel a chill down your spine. You are not alone...\n");
        }
    }

    return 0;
}