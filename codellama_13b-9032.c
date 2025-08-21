//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: invasive
/*
 * C Product Inventory System Example Program
 *
 * In this program, we will create a simple inventory system for a product.
 * The system will allow the user to add, remove, and update products.
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 30
#define MAX_PRICE 1000

// Define the structure for a product
typedef struct {
  char name[MAX_NAME_LENGTH];
  float price;
} Product;

// Define the structure for the inventory system
typedef struct {
  Product products[MAX_PRODUCTS];
  int num_products;
} Inventory;

// Function to add a product to the inventory
void add_product(Inventory* inventory, char* name, float price) {
  if (inventory->num_products >= MAX_PRODUCTS) {
    printf("Inventory is full.\n");
    return;
  }

  Product product;
  strcpy(product.name, name);
  product.price = price;

  inventory->products[inventory->num_products] = product;
  inventory->num_products++;
}

// Function to remove a product from the inventory
void remove_product(Inventory* inventory, char* name) {
  for (int i = 0; i < inventory->num_products; i++) {
    if (strcmp(inventory->products[i].name, name) == 0) {
      for (int j = i; j < inventory->num_products - 1; j++) {
        inventory->products[j] = inventory->products[j + 1];
      }
      inventory->num_products--;
      return;
    }
  }
  printf("Product not found.\n");
}

// Function to update the price of a product
void update_price(Inventory* inventory, char* name, float price) {
  for (int i = 0; i < inventory->num_products; i++) {
    if (strcmp(inventory->products[i].name, name) == 0) {
      inventory->products[i].price = price;
      return;
    }
  }
  printf("Product not found.\n");
}

// Function to print the inventory
void print_inventory(Inventory* inventory) {
  for (int i = 0; i < inventory->num_products; i++) {
    printf("%s - %f\n", inventory->products[i].name, inventory->products[i].price);
  }
}

int main() {
  Inventory inventory;
  inventory.num_products = 0;

  // Add products to the inventory
  add_product(&inventory, "Apple", 2.50);
  add_product(&inventory, "Banana", 1.50);
  add_product(&inventory, "Orange", 3.00);

  // Remove a product from the inventory
  remove_product(&inventory, "Banana");

  // Update the price of a product
  update_price(&inventory, "Orange", 3.50);

  // Print the inventory
  print_inventory(&inventory);

  return 0;
}