//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global variables
int inventory_size = 100;
char inventory[100][20];
int item_count = 0;

void add_item(char item_name[]) {
  if (item_count >= inventory_size) {
    printf("Error: Inventory is full.\n");
    return;
  }

  strcpy(inventory[item_count], item_name);
  item_count++;
}

void search_item(char item_name[]) {
  int i = 0;
  for (i = 0; i < item_count; i++) {
    if (strcmp(inventory[i], item_name) == 0) {
      printf("Item found: %s\n", inventory[i]);
      return;
    }
  }

  printf("Item not found.\n");
}

void remove_item(char item_name[]) {
  int i = 0;
  for (i = 0; i < item_count; i++) {
    if (strcmp(inventory[i], item_name) == 0) {
      strcpy(inventory[i], "");
      item_count--;
      return;
    }
  }

  printf("Item not found.\n");
}

int main() {
  add_item("Apple");
  add_item("Banana");
  add_item("Orange");
  search_item("Apple");
  remove_item("Banana");
  search_item("Banana");

  return 0;
}