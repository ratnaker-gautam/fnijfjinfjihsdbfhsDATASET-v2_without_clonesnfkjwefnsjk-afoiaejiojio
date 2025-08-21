//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products that can be stored in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
  char name[50];
  int quantity;
  float price;
} product;

// Define the structure of the inventory
typedef struct inventory {
  product products[MAX_PRODUCTS];
  int num_products;
} inventory;

// Create a new product
product create_product(char *name, int quantity, float price) {
  product new_product;
  strcpy(new_product.name, name);
  new_product.quantity = quantity;
  new_product.price = price;
  return new_product;
}

// Add a product to the inventory
void add_product(inventory *inv, product product) {
  if (inv->num_products < MAX_PRODUCTS) {
    inv->products[inv->num_products] = product;
    inv->num_products++;
  } else {
    printf("Error: Inventory is full!\n");
  }
}

// Remove a product from the inventory
void remove_product(inventory *inv, char *name) {
  int i;
  for (i = 0; i < inv->num_products; i++) {
    if (strcmp(inv->products[i].name, name) == 0) {
      inv->products[i] = inv->products[inv->num_products - 1];
      inv->num_products--;
      return;
    }
  }
  printf("Error: Product not found!\n");
}

// Update the quantity of a product in the inventory
void update_quantity(inventory *inv, char *name, int new_quantity) {
  int i;
  for (i = 0; i < inv->num_products; i++) {
    if (strcmp(inv->products[i].name, name) == 0) {
      inv->products[i].quantity = new_quantity;
      return;
    }
  }
  printf("Error: Product not found!\n");
}

// Print the inventory
void print_inventory(inventory inv) {
  int i;
  printf("Inventory:\n");
  for (i = 0; i < inv.num_products; i++) {
    printf("  - %s: %d units at $%.2f each\n", inv.products[i].name, inv.products[i].quantity, inv.products[i].price);
  }
}

// Main function
int main() {
  // Create a new inventory
  inventory inv;
  inv.num_products = 0;

  // Add some products to the inventory
  add_product(&inv, create_product("Apple", 10, 1.00));
  add_product(&inv, create_product("Orange", 5, 1.50));
  add_product(&inv, create_product("Banana", 15, 2.00));

  // Print the inventory
  print_inventory(inv);

  // Remove a product from the inventory
  remove_product(&inv, "Orange");

  // Update the quantity of a product in the inventory
  update_quantity(&inv, "Apple", 15);

  // Print the inventory again
  print_inventory(inv);

  return 0;
}