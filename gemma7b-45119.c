//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_PLAYER 2

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

typedef struct Player {
    char name[20];
    Item items[MAX_ITEMS];
    int item_count;
    int inventory_space;
} Player;

Player players[MAX_PLAYER];

void initialize_players() {
    for (int i = 0; i < MAX_PLAYER; i++) {
        players[i].name[0] = '\0';
        players[i].item_count = 0;
        players[i].inventory_space = MAX_ITEMS;
    }
}

void add_item(Player *player, Item item) {
    player->items[player->item_count++] = item;
}

void list_items(Player *player) {
    for (int i = 0; i < player->item_count; i++) {
        printf("%s: %d, Price: %.2f\n", player->items[i].name, player->items[i].quantity, player->items[i].price);
    }
}

int main() {
    initialize_players();

    Item item1 = {"Apple", 10, 1.20};
    Item item2 = {"Banana", 5, 1.30};
    Item item3 = {"Orange", 7, 1.40};

    add_item(&players[0], item1);
    add_item(&players[0], item2);
    add_item(&players[0], item3);

    list_items(&players[0]);

    return 0;
}