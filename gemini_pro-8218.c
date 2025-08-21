//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEMS 50

typedef struct {
  char name[50];
  int quantity;
  int weight;
  int value;
} Item;

int main() {
  Item inventory[MAX_ITEMS];
  int num_items = 0;

  // Populate the inventory with some post-apocalyptic items
  strcpy(inventory[0].name, "Water");
  inventory[0].quantity = 10;
  inventory[0].weight = 1;
  inventory[0].value = 20;

  strcpy(inventory[1].name, "Food");
  inventory[1].quantity = 5;
  inventory[1].weight = 2;
  inventory[1].value = 30;

  strcpy(inventory[2].name, "Medicine");
  inventory[2].quantity = 2;
  inventory[2].weight = 1;
  inventory[2].value = 50;

  strcpy(inventory[3].name, "Ammunition");
  inventory[3].quantity = 100;
  inventory[3].weight = 5;
  inventory[3].value = 10;

  strcpy(inventory[4].name, "Tools");
  inventory[4].quantity = 5;
  inventory[4].weight = 3;
  inventory[4].value = 20;

  // Print the inventory
  printf("Inventory:\n");
  for (int i = 0; i < num_items; i++) {
    printf("%s (%dx%d lbs, %d caps)\n", inventory[i].name, inventory[i].quantity, inventory[i].weight, inventory[i].value);
  }

  // Add a new item to the inventory
  strcpy(inventory[num_items].name, "Radio");
  inventory[num_items].quantity = 1;
  inventory[num_items].weight = 2;
  inventory[num_items].value = 30;
  num_items++;

  // Print the updated inventory
  printf("\nUpdated Inventory:\n");
  for (int i = 0; i < num_items; i++) {
    printf("%s (%dx%d lbs, %d caps)\n", inventory[i].name, inventory[i].quantity, inventory[i].weight, inventory[i].value);
  }

  return 0;
}