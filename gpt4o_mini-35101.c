//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INVENTORY 5

typedef struct {
    char name[50];
    int health;
    int attack;
} Character;

typedef struct {
    char name[50];
    int attack;
} Item;

typedef struct {
    char description[256];
    int hasEnemy;
    Item loot;
} Room;

void initializeRoom(Room *room, const char *description, int hasEnemy, Item loot) {
    strcpy(room->description, description);
    room->hasEnemy = hasEnemy;
    room->loot = loot;
}

void displayRoom(const Room *room) {
    printf("%s\n", room->description);
    if (room->hasEnemy) {
        printf("An enemy lurks in the shadows!\n");
    }
    if (room->loot.attack > 0) {
        printf("You see a shiny item: %s (Attack: %d)\n", room->loot.name, room->loot.attack);
    }
}

void battle(Character *player) {
    printf("You engage in battle!\n");
    // Simple battle mechanics
    player->health -= 10; // the enemy deals 10 damage
    printf("You took 10 damage. Remaining health: %d\n", player->health);
}

void enterRoom(Character *player, Room *room) {
    displayRoom(room);
    if (room->hasEnemy) {
        battle(player);
        if (player->health <= 0) {
            printf("You have been defeated! Game over.\n");
            exit(0);
        }
    }
}

void showInventory(Item inventory[], int itemCount) {
    printf("Your Inventory:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("- %s (Attack: %d)\n", inventory[i].name, inventory[i].attack);
    }
}

void collectItem(Item inventory[], int *itemCount, Item loot) {
    if (*itemCount < MAX_INVENTORY) {
        inventory[*itemCount] = loot;
        (*itemCount)++;
        printf("You have collected %s!\n", loot.name);
    } else {
        printf("Your inventory is full!\n");
    }
}

int main() {
    Character player = {"Brave Warrior", 100, 20};
    Item inventory[MAX_INVENTORY];
    int itemCount = 0;

    Item sword = {"Sword", 15};
    Item shield = {"Shield", 5};
    Item potion = {"Healing Potion", 0};

    Room rooms[3];
    initializeRoom(&rooms[0], "You are in a dark forest. The path splits ahead.", 1, sword);
    initializeRoom(&rooms[1], "You are at the entrance of a haunted castle.", 0, shield);
    initializeRoom(&rooms[2], "You find a small village with friendly faces.", 0, potion);

    int currentRoom = 0;

    while (1) {
        printf("\n%s's Health: %d\n", player.name, player.health);
        enterRoom(&player, &rooms[currentRoom]);

        if (rooms[currentRoom].loot.attack > 0) {
            collectItem(inventory, &itemCount, rooms[currentRoom].loot);
        }

        char choice[3];
        printf("Choose your next action: [N]ext room, [I]nventory, [Q]uit: ");
        scanf("%s", choice);

        if (strcmp(choice, "N") == 0) {
            currentRoom++;
            if (currentRoom >= 3) {
                printf("You have explored all rooms; returning to the first room...\n");
                currentRoom = 0;
            }
        } else if (strcmp(choice, "I") == 0) {
            showInventory(inventory, itemCount);
        } else if (strcmp(choice, "Q") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else {
            printf("Invalid action! Please choose again.\n");
        }
    }

    return 0;
}