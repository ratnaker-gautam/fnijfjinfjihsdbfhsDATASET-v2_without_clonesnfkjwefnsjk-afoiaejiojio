//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_STORAGE 1000

// Structures for storing item and storage information
typedef struct {
  char name[20];
  int quantity;
  int cost;
} Item;

typedef struct {
  Item items[MAX_ITEMS];
  int capacity;
  int used;
} Storage;

// Function prototypes
void initializeStorage(Storage* storage);
void addItem(Storage* storage, Item item);
void removeItem(Storage* storage, char* name);
void printStorage(Storage* storage);

int main() {
  Storage storage;
  initializeStorage(&storage);

  // Add items to storage
  Item item1 = {"Apple", 10, 5};
  Item item2 = {"Banana", 20, 3};
  Item item3 = {"Orange", 5, 2};
  Item item4 = {"Grapes", 15, 4};
  Item item5 = {"Pear", 25, 6};

  addItem(&storage, item1);
  addItem(&storage, item2);
  addItem(&storage, item3);
  addItem(&storage, item4);
  addItem(&storage, item5);

  // Remove item from storage
  removeItem(&storage, "Orange");

  // Print storage information
  printStorage(&storage);

  return 0;
}

void initializeStorage(Storage* storage) {
  storage->capacity = MAX_STORAGE;
  storage->used = 0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    storage->items[i].name[0] = '\0';
    storage->items[i].quantity = 0;
    storage->items[i].cost = 0;
  }
}

void addItem(Storage* storage, Item item) {
  if (storage->used < storage->capacity) {
    int index = 0;
    while (storage->items[index].name[0] != '\0') {
      index++;
    }
    strcpy(storage->items[index].name, item.name);
    storage->items[index].quantity = item.quantity;
    storage->items[index].cost = item.cost;
    storage->used++;
  } else {
    printf("Storage is full.\n");
  }
}

void removeItem(Storage* storage, char* name) {
  int index = 0;
  while (strcmp(storage->items[index].name, name) != 0 && storage->items[index].name[0] != '\0') {
    index++;
  }
  if (storage->items[index].name[0] != '\0') {
    storage->items[index].name[0] = '\0';
    storage->items[index].quantity = 0;
    storage->items[index].cost = 0;
    storage->used--;
  } else {
    printf("Item not found.\n");
  }
}

void printStorage(Storage* storage) {
  printf("Storage Information:\n");
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (storage->items[i].name[0] != '\0') {
      printf("%s - %d - %d\n", storage->items[i].name, storage->items[i].quantity, storage->items[i].cost);
    }
  }
  printf("Capacity: %d\n", storage->capacity);
  printf("Used: %d\n", storage->used);
}