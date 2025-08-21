//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Romeo and Juliet
// Warehouse Management System in Romeo and Juliet's Love
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Romeo and Juliet's love items
#define ROMEO_ITEMS 3
#define JULIET_ITEMS 2
char romeoItems[ROMEO_ITEMS][20] = {"Love Letters", "Sonnets", "Daggers"};
char julietItems[JULIET_ITEMS][20] = {"Potions", "Perfume"};

// Warehouse management functions
void addRomeoItem(char* item);
void addJulietItem(char* item);
void removeItem(char* item);
void listInventory();

// Romeo and Juliet's love story
int main() {
  // Romeo's warehouse
  printf("Romeo's Warehouse\n");
  for (int i = 0; i < ROMEO_ITEMS; i++) {
    addRomeoItem(romeoItems[i]);
  }
  listInventory();

  // Juliet's warehouse
  printf("\nJuliet's Warehouse\n");
  for (int i = 0; i < JULIET_ITEMS; i++) {
    addJulietItem(julietItems[i]);
  }
  listInventory();

  // Romeo and Juliet exchange items
  printf("\nRomeo and Juliet exchange items\n");
  removeItem("Love Letters");
  addJulietItem("Love Letters");
  removeItem("Potions");
  addRomeoItem("Potions");

  // Juliet's warehouse after the exchange
  printf("\nJuliet's Warehouse after the exchange\n");
  listInventory();

  return 0;
}

// Add an item to Romeo's warehouse
void addRomeoItem(char* item) {
  printf("Romeo adds %s to his warehouse\n", item);
}

// Add an item to Juliet's warehouse
void addJulietItem(char* item) {
  printf("Juliet adds %s to her warehouse\n", item);
}

// Remove an item from the warehouse
void removeItem(char* item) {
  printf("The item %s is removed from the warehouse\n", item);
}

// List the inventory of the warehouse
void listInventory() {
  printf("Warehouse Inventory:\n");
}