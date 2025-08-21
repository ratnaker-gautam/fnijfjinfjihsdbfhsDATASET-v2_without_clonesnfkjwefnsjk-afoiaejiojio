//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_ITEMS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    int value;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int gold;
    Item inventory[MAX_ITEMS];
    int num_items;
} Player;

void init_player(Player* player) {
    strcpy(player->name, "Sir Unknown");
    player->gold = 100;
    player->num_items = 0;
}

void add_item(Player* player, const char* name, int quantity, int value) {
    if (player->num_items >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(player->inventory[player->num_items].name, name);
    player->inventory[player->num_items].quantity = quantity;
    player->inventory[player->num_items].value = value;

    player->num_items++;
}

void display_inventory(const Player* player) {
    printf("Inventory:\n");
    for (int i = 0; i < player->num_items; i++) {
        printf("%s (%d)\n", player->inventory[i].name, player->inventory[i].quantity);
    }
}

int main() {
    Player player;
    init_player(&player);

    add_item(&player, "Sword", 1, 50);
    add_item(&player, "Shield", 1, 30);
    add_item(&player, "Helmet", 1, 20);

    display_inventory(&player);

    return 0;
}