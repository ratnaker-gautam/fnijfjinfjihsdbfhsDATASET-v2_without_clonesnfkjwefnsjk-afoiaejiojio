//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_PLAYERS 10

typedef struct Item {
  char name[20];
  int quantity;
  float price;
} Item;

typedef struct Player {
  char name[20];
  Item items[MAX_ITEMS];
  int numItems;
  int inventoryCapacity;
  int score;
} Player;

Player players[MAX_PLAYERS];

Item items[MAX_ITEMS];

void initializeItems() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    items[i].name[0] = '\0';
    items[i].quantity = 0;
    items[i].price = 0.0f;
  }
}

void initializePlayers() {
  for (int i = 0; i < MAX_PLAYERS; i++) {
    players[i].name[0] = '\0';
    players[i].numItems = 0;
    players[i].inventoryCapacity = 0;
    players[i].score = 0;
  }
}

void addToInventory(Player *player, Item item) {
  player->items[player->numItems++] = item;
}

void displayInventory(Player *player) {
  for (int i = 0; i < player->numItems; i++) {
    printf("%s: %d, Price: %.2f\n", player->items[i].name, player->items[i].quantity, player->items[i].price);
  }
}

int main() {
  initializeItems();
  initializePlayers();

  // Add items to the warehouse
  Item item1 = {"Apple", 10, 1.20f};
  addToInventory(&players[0], item1);
  Item item2 = {"Banana", 5, 1.50f};
  addToInventory(&players[0], item2);

  // Display the player's inventory
  displayInventory(&players[0]);

  return 0;
}