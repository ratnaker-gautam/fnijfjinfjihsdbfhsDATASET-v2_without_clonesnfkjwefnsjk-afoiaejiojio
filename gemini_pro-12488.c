//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
  int id;
  char name[50];
  int quantity;
  float price;
} product_t;

// Define the inventory of products
product_t inventory[MAX_PRODUCTS];

// Define the current number of products in the inventory
int num_products = 0;

// Function to add a product to the inventory
void add_product(product_t product) {
  // Check if the inventory is full
  if (num_products >= MAX_PRODUCTS) {
    printf("Error: Inventory is full.\n");
    return;
  }

  // Add the product to the inventory
  inventory[num_products++] = product;
}

// Function to remove a product from the inventory
void remove_product(int id) {
  // Find the product in the inventory
  int index = -1;
  for (int i = 0; i < num_products; i++) {
    if (inventory[i].id == id) {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1) {
    printf("Error: Product not found.\n");
    return;
  }

  // Remove the product from the inventory
  for (int i = index; i < num_products - 1; i++) {
    inventory[i] = inventory[i + 1];
  }
  num_products--;
}

// Function to update a product in the inventory
void update_product(product_t product) {
  // Find the product in the inventory
  int index = -1;
  for (int i = 0; i < num_products; i++) {
    if (inventory[i].id == product.id) {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1) {
    printf("Error: Product not found.\n");
    return;
  }

  // Update the product in the inventory
  inventory[index] = product;
}

// Function to print the inventory of products
void print_inventory() {
  printf("Inventory:\n");
  for (int i = 0; i < num_products; i++) {
    printf("  %d %s %d %.2f\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
  }
}

// Main function
int main() {
  // Add some products to the inventory
  add_product((product_t){1, "Apple", 10, 1.0});
  add_product((product_t){2, "Banana", 20, 2.0});
  add_product((product_t){3, "Orange", 30, 3.0});

  // Print the inventory
  print_inventory();

  // Remove a product from the inventory
  remove_product(2);

  // Print the inventory
  print_inventory();

  // Update a product in the inventory
  update_product((product_t){1, "Apple", 20, 1.5});

  // Print the inventory
  print_inventory();

  return 0;
}