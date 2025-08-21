//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: puzzling
/*
 * Product Inventory System
 *
 * This program simulates a product inventory system that allows users to add, remove, and view products.
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of products that can be stored
#define MAX_PRODUCTS 100

// Define the product structure
typedef struct {
  char name[50];
  int quantity;
} Product;

// Define the inventory structure
typedef struct {
  Product products[MAX_PRODUCTS];
  int num_products;
} Inventory;

// Function to add a product to the inventory
void addProduct(Inventory *inventory, char *name, int quantity) {
  // Check if the inventory is full
  if (inventory->num_products == MAX_PRODUCTS) {
    printf("Inventory is full.\n");
    return;
  }

  // Add the product to the inventory
  strcpy(inventory->products[inventory->num_products].name, name);
  inventory->products[inventory->num_products].quantity = quantity;
  inventory->num_products++;
}

// Function to remove a product from the inventory
void removeProduct(Inventory *inventory, char *name) {
  // Check if the product exists in the inventory
  int index = -1;
  for (int i = 0; i < inventory->num_products; i++) {
    if (strcmp(inventory->products[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  // If the product exists, remove it from the inventory
  if (index != -1) {
    inventory->num_products--;
    for (int i = index; i < inventory->num_products; i++) {
      strcpy(inventory->products[i].name, inventory->products[i + 1].name);
      inventory->products[i].quantity = inventory->products[i + 1].quantity;
    }
  } else {
    printf("Product not found in inventory.\n");
  }
}

// Function to view the inventory
void viewInventory(Inventory *inventory) {
  printf("Inventory:\n");
  for (int i = 0; i < inventory->num_products; i++) {
    printf("%s: %d\n", inventory->products[i].name, inventory->products[i].quantity);
  }
}

int main() {
  // Create a new inventory
  Inventory inventory;
  inventory.num_products = 0;

  // Add some products to the inventory
  addProduct(&inventory, "Apples", 10);
  addProduct(&inventory, "Bananas", 20);
  addProduct(&inventory, "Oranges", 30);

  // Remove a product from the inventory
  removeProduct(&inventory, "Oranges");

  // View the inventory
  viewInventory(&inventory);

  return 0;
}