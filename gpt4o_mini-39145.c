//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5

typedef struct {
    char name[30];
    int found;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    Room room;
    int health;
    int score;
} Player;

void initializeGame(Player *player);
void printRoom(const Room *room);
void moveToRoom(Player *player, const char *direction);
void collectItem(Player *player, const char *itemName);
void printInventory(const Player *player);
int isGameOver(const Player *player);

int main() {
    Player player;
    initializeGame(&player);
    
    char command[50];
    
    printf("Welcome to the Mystic Forest Adventure!\n");

    while (!isGameOver(&player)) {
        printRoom(&player.room);
        
        printf("Enter a command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strncmp(command, "move ", 5) == 0) {
            moveToRoom(&player, command + 5);
        } else if (strncmp(command, "collect ", 8) == 0) {
            collectItem(&player, command + 8);
        } else if (strcmp(command, "inventory") == 0) {
            printInventory(&player);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Unknown command. Try again.\n");
        }
    }

    return 0;
}

void initializeGame(Player *player) {
    player->health = 100;
    player->score = 0;
    
    strcpy(player->room.description, "You find yourself in a mystical forest clearing...");
    player->room.itemCount = 0;

    // Giving the player some items in the room
    strcpy(player->room.items[0].name, "golden apple");
    player->room.items[0].found = 0;
    strcpy(player->room.items[1].name, "silver sword");
    player->room.items[1].found = 0;
    strcpy(player->room.items[2].name, "mystic stone");
    player->room.items[2].found = 0;
    player->room.itemCount = 3;
}

void printRoom(const Room *room) {
    printf("\n--- Room Description ---\n");
    printf("%s\n", room->description);
    printf("Items in the room:\n");
    for (int i = 0; i < room->itemCount; i++) {
        if (!room->items[i].found) {
            printf("- %s\n", room->items[i].name);
        }
    }
    printf("------------------------\n");
}

void moveToRoom(Player *player, const char *direction) {
    // Simple movement logic (not functional yet, just a placeholder)
    printf("You move %s.\n", direction);
    if (strcmp(direction, "north") == 0) {
        printf("You encounter a troll!\n");
        player->health -= 20;
        printf("You lose 20 health. Current health: %d\n", player->health);
    } else if (strcmp(direction, "south") == 0) {
        printf("You find a hidden path...\n");
    } else {
        printf("There's nothing in that direction.\n");
    }
}

void collectItem(Player *player, const char *itemName) {
    for (int i = 0; i < player->room.itemCount; i++) {
        if (strcmp(player->room.items[i].name, itemName) == 0 && !player->room.items[i].found) {
            player->room.items[i].found = 1;
            player->score += 10;
            printf("You collected a %s! Score: %d\n", itemName, player->score);
            return;
        }
    }
    printf("Item not found or already collected.\n");
}

void printInventory(const Player *player) {
    printf("\n--- Inventory ---\n");
    printf("Score: %d\n", player->score);
    printf("------------------\n");
}

int isGameOver(const Player *player) {
    if (player->health <= 0) {
        printf("Game Over! You have succumbed to the dangers of the forest.\n");
        return 1;
    }
    return 0;
}