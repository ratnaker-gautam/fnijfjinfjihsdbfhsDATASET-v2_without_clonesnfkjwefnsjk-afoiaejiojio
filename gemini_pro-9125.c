//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: brave
#include <stdio.h>
#include <stdlib.h>

// Define the product structure
typedef struct Product {
  int id;
  char *name;
  int quantity;
  float price;
} Product;

// Define the inventory array
Product inventory[100];

// Initialize the inventory array
void init_inventory() {
  for (int i = 0; i < 100; i++) {
    inventory[i].id = 0;
    inventory[i].name = NULL;
    inventory[i].quantity = 0;
    inventory[i].price = 0.0;
  }
}

// Add a product to the inventory
void add_product(int id, char *name, int quantity, float price) {
  // Find an empty slot in the inventory array
  int i = 0;
  while (inventory[i].id != 0 && i < 100) {
    i++;
  }

  // If there is no empty slot, return an error
  if (i == 100) {
    printf("Error: Inventory is full!\n");
    return;
  }

  // Add the product to the inventory array
  inventory[i].id = id;
  inventory[i].name = name;
  inventory[i].quantity = quantity;
  inventory[i].price = price;
}

// Remove a product from the inventory
void remove_product(int id) {
  // Find the product in the inventory array
  int i = 0;
  while (inventory[i].id != id && i < 100) {
    i++;
  }

  // If the product is not found, return an error
  if (i == 100) {
    printf("Error: Product not found!\n");
    return;
  }

  // Remove the product from the inventory array
  inventory[i].id = 0;
  inventory[i].name = NULL;
  inventory[i].quantity = 0;
  inventory[i].price = 0.0;
}

// Update the quantity of a product in the inventory
void update_quantity(int id, int quantity) {
  // Find the product in the inventory array
  int i = 0;
  while (inventory[i].id != id && i < 100) {
    i++;
  }

  // If the product is not found, return an error
  if (i == 100) {
    printf("Error: Product not found!\n");
    return;
  }

  // Update the quantity of the product
  inventory[i].quantity = quantity;
}

// Print the inventory
void print_inventory() {
  printf("Inventory:\n");
  for (int i = 0; i < 100; i++) {
    if (inventory[i].id != 0) {
      printf("Product %d: %s (%d, $%.2f)\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
  }
}

// Main function
int main() {
  // Initialize the inventory
  init_inventory();

  // Add some products to the inventory
  add_product(1, "Product 1", 10, 10.0);
  add_product(2, "Product 2", 20, 20.0);
  add_product(3, "Product 3", 30, 30.0);

  // Print the inventory
  print_inventory();

  // Remove a product from the inventory
  remove_product(2);

  // Update the quantity of a product in the inventory
  update_quantity(1, 5);

  // Print the inventory again
  print_inventory();

  return 0;
}