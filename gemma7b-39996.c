//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NUM 100
#define MAX_PLAYER_NUM 2

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

typedef struct Player {
    char name[20];
    Item items[MAX_ITEM_NUM];
    int inventorySize;
    int currentPosition;
} Player;

Player players[MAX_PLAYER_NUM];

void initializePlayers() {
    for (int i = 0; i < MAX_PLAYER_NUM; i++) {
        players[i].inventorySize = 0;
        players[i].currentPosition = 0;
    }
}

void addItem(Player *player, Item item) {
    player->items[player->inventorySize++] = item;
}

void removeItem(Player *player, Item item) {
    for (int i = 0; i < player->inventorySize; i++) {
        if (strcmp(player->items[i].name, item.name) == 0) {
            for (int j = i; j < player->inventorySize - 1; j++) {
                player->items[j] = player->items[j + 1];
            }
            player->inventorySize--;
            return;
        }
    }
    printf("Item not found.\n");
}

void showInventory(Player *player) {
    printf("Inventory of %s:\n", player->name);
    for (int i = 0; i < player->inventorySize; i++) {
        printf("%s: %d, Price: %.2f\n", player->items[i].name, player->items[i].quantity, player->items[i].price);
    }
}

int main() {
    initializePlayers();

    Item item1 = {"Sword", 10, 50.0};
    Item item2 = {"Shield", 5, 20.0};
    Item item3 = {"Potion", 20, 10.0};

    addItem(&players[0], item1);
    addItem(&players[0], item2);
    addItem(&players[0], item3);

    showInventory(&players[0]);

    removeItem(&players[0], item2);

    showInventory(&players[0]);

    return 0;
}