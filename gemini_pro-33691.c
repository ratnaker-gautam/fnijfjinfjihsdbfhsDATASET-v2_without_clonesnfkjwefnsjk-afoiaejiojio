//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[50];
  int quantity;
  float price;
} item_t;

typedef struct {
  item_t items[100];
  int num_items;
} store_t;

store_t store;

void add_item(char *name, int quantity, float price) {
  strcpy(store.items[store.num_items].name, name);
  store.items[store.num_items].quantity = quantity;
  store.items[store.num_items].price = price;
  store.num_items++;
}

void print_items() {
  for (int i = 0; i < store.num_items; i++) {
    printf("%s: %d %f\n", store.items[i].name, store.items[i].quantity, store.items[i].price);
  }
}

void sell_item(char *name, int quantity) {
  for (int i = 0; i < store.num_items; i++) {
    if (strcmp(store.items[i].name, name) == 0) {
      if (store.items[i].quantity >= quantity) {
        store.items[i].quantity -= quantity;
        printf("Sold %d %s\n", quantity, name);
        return;
      } else {
        printf("Not enough %s in stock\n", name);
        return;
      }
    }
  }
  printf("Item not found\n");
}

int main() {
  add_item("Healing Potion", 10, 10.0);
  add_item("Mana Potion", 5, 5.0);
  add_item("Sword", 1, 100.0);
  add_item("Shield", 1, 50.0);
  add_item("Armor", 1, 150.0);

  print_items();

  sell_item("Healing Potion", 5);
  sell_item("Sword", 1);
  sell_item("Armor", 1);

  print_items();

  return 0;
}