//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 20

struct item {
  char name[ITEM_NAME_LENGTH];
  int quantity;
  float price;
  time_t timestamp;
};

struct item items[MAX_ITEMS];

void add_item(char *name, int quantity, float price) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].quantity == 0) {
      strcpy(items[i].name, name);
      items[i].quantity = quantity;
      items[i].price = price;
      items[i].timestamp = time(NULL);
      return;
    }
  }

  printf("Error: Inventory full.\n");
}

void update_item(char *name, int quantity) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = quantity;
      items[i].timestamp = time(NULL);
      return;
    }
  }

  printf("Error: Item not found.\n");
}

void list_items() {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].quantity > 0) {
      printf("%s - %d - $%.2f (Last updated: %s)\n", items[i].name, items[i].quantity, items[i].price, asctime(localtime(&items[i].timestamp)));
    }
  }
}

void main() {
  add_item("Cyberpunk Sword", 10, 200.0);
  add_item("Flying Motorcycle", 5, 150.0);
  add_item("Neural Helmet", 2, 250.0);

  list_items();

  update_item("Cyberpunk Sword", 15);

  list_items();
}