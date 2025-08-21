//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: random
/*
 * C Product Inventory System
 *
 * This program manages the inventory of a product. It allows you to add, remove, and update
 * products in the inventory, as well as view the current inventory.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

// Define the product structure
typedef struct {
  char name[30];
  int quantity;
  double price;
} Product;

// Define the inventory structure
typedef struct {
  Product products[MAX_PRODUCTS];
  int num_products;
} Inventory;

// Function prototypes
void add_product(Inventory *inventory, char *name, int quantity, double price);
void remove_product(Inventory *inventory, char *name);
void update_product(Inventory *inventory, char *name, int quantity, double price);
void view_inventory(Inventory *inventory);

int main() {
  // Create an inventory
  Inventory inventory;
  inventory.num_products = 0;

  // Add some products to the inventory
  add_product(&inventory, "Apples", 10, 1.50);
  add_product(&inventory, "Bananas", 20, 2.50);
  add_product(&inventory, "Oranges", 30, 3.00);

  // Update the quantity of a product
  update_product(&inventory, "Apples", 15, 1.50);

  // Remove a product from the inventory
  remove_product(&inventory, "Bananas");

  // View the current inventory
  view_inventory(&inventory);

  return 0;
}

// Function definitions
void add_product(Inventory *inventory, char *name, int quantity, double price) {
  // Check if the inventory is full
  if (inventory->num_products == MAX_PRODUCTS) {
    printf("Inventory is full. Cannot add more products.\n");
    return;
  }

  // Add the product to the inventory
  strcpy(inventory->products[inventory->num_products].name, name);
  inventory->products[inventory->num_products].quantity = quantity;
  inventory->products[inventory->num_products].price = price;
  inventory->num_products++;
}

void remove_product(Inventory *inventory, char *name) {
  // Find the product in the inventory
  int i;
  for (i = 0; i < inventory->num_products; i++) {
    if (strcmp(inventory->products[i].name, name) == 0) {
      break;
    }
  }

  // Check if the product was found
  if (i == inventory->num_products) {
    printf("Product '%s' not found in the inventory.\n", name);
    return;
  }

  // Remove the product from the inventory
  for (int j = i; j < inventory->num_products - 1; j++) {
    inventory->products[j] = inventory->products[j + 1];
  }
  inventory->num_products--;
}

void update_product(Inventory *inventory, char *name, int quantity, double price) {
  // Find the product in the inventory
  int i;
  for (i = 0; i < inventory->num_products; i++) {
    if (strcmp(inventory->products[i].name, name) == 0) {
      break;
    }
  }

  // Check if the product was found
  if (i == inventory->num_products) {
    printf("Product '%s' not found in the inventory.\n", name);
    return;
  }

  // Update the product quantity and price
  inventory->products[i].quantity = quantity;
  inventory->products[i].price = price;
}

void view_inventory(Inventory *inventory) {
  // Print the inventory
  for (int i = 0; i < inventory->num_products; i++) {
    printf("%s: %d @ $%.2f\n", inventory->products[i].name, inventory->products[i].quantity, inventory->products[i].price);
  }
}