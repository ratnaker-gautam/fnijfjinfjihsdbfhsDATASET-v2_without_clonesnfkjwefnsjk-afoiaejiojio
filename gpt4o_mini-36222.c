//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ITEM_LEN 20

typedef struct {
    char description[100];
    char item[MAX_ITEM_LEN];
    int hasGhost;
} Room;

typedef struct {
    char name[20];
    int health;
    int inventoryCount;
    char inventory[MAX_ROOMS][MAX_ITEM_LEN];
} Player;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dark hallway. There are doors to the left and right.");
    strcpy(rooms[0].item, "Old Key");
    rooms[0].hasGhost = 1;

    strcpy(rooms[1].description, "You entered the kitchen. It's filled with spider webs.");
    strcpy(rooms[1].item, "Moldy Bread");
    rooms[1].hasGhost = 0;

    strcpy(rooms[2].description, "This is the living room. There's a dusty couch here.");
    strcpy(rooms[2].item, "Cursed Doll");
    rooms[2].hasGhost = 1;

    strcpy(rooms[3].description, "You've arrived at the basement. It's eerily quiet.");
    strcpy(rooms[3].item, "Broken Lantern");
    rooms[3].hasGhost = 0;

    strcpy(rooms[4].description, "You entered the attic. The air is thick with dust.");
    strcpy(rooms[4].item, "Ancient Book");
    rooms[4].hasGhost = 1;

    // More rooms can be initialized here...
}

void printRoomDescription(Room *room) {
    printf("%s\n", room->description);
    if (strlen(room->item) > 0) {
        printf("You see an item: %s\n", room->item);
    }
}

void encounterGhost(Player *player) {
    printf("A ghost appears! You may flee or confront it.\n");
    printf("1. Flee\n2. Confront\n");
    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You ran away safely!\n");
    } else if (choice == 2) {
        player->health -= 10;
        printf("You confronted the ghost! You lost 10 health. Current health: %d\n", player->health);
    } else {
        printf("Invalid choice! Choose again.\n");
        encounterGhost(player);
    }
}

void addItemToInventory(Player *player, Room *room) {
    if (player->inventoryCount < MAX_ROOMS && strlen(room->item) > 0) {
        strcpy(player->inventory[player->inventoryCount], room->item);
        player->inventoryCount++;
        printf("You picked up: %s\n", room->item);
        memset(room->item, 0, sizeof(room->item)); // Remove the item from the room
    } else {
        printf("Inventory full or no item to pick up.\n");
    }
}

void playGame() {
    Room rooms[MAX_ROOMS];
    Player player = {.health = 100, .inventoryCount = 0};
    strcpy(player.name, "Player");

    initializeRooms(rooms);
    srand(time(0));
    int currentRoomIndex = 0;

    while (player.health > 0) {
        printRoomDescription(&rooms[currentRoomIndex]);

        if (rooms[currentRoomIndex].hasGhost) {
            encounterGhost(&player);
        }

        printf("Do you want to pick up the item? (1 for Yes, 0 for No): ");
        int pickUp;
        scanf("%d", &pickUp);
        if (pickUp == 1) {
            addItemToInventory(&player, &rooms[currentRoomIndex]);
        }

        printf("Choose your next room (0-%d), or -1 to quit: ", MAX_ROOMS - 1);
        scanf("%d", &currentRoomIndex);
        if (currentRoomIndex == -1) break;

        if (currentRoomIndex < 0 || currentRoomIndex >= MAX_ROOMS) {
            printf("Invalid room! Try again.\n");
            currentRoomIndex = 0; // Reset to the first room on invalid input.
        }
    }

    if (player.health <= 0) {
        printf("You have succumbed to your fears...\nGame Over.\n");
    } else {
        printf("Thanks for playing!\n");
    }
}

int main() {
    printf("Welcome to the Haunted House Simulator!\n");
    playGame();
    return 0;
}