//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A struct to represent a product
typedef struct product {
  char name[50];
  int quantity;
  float price;
} product;

// Array of products
product inventory[100];

// Number of products in inventory
int num_products = 0;

// Function to add a product to inventory
void add_product(char *name, int quantity, float price) {
  // Check if the inventory is full
  if (num_products == 100) {
    printf("Error: Inventory is full.\n");
    return;
  }

  // Add the product to the inventory
  strcpy(inventory[num_products].name, name);
  inventory[num_products].quantity = quantity;
  inventory[num_products].price = price;

  // Increment the number of products in inventory
  num_products++;
}

// Function to remove a product from inventory
void remove_product(char *name) {
  // Find the product in the inventory
  int index = -1;
  for (int i = 0; i < num_products; i++) {
    if (strcmp(inventory[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  // If the product was not found, print an error message
  if (index == -1) {
    printf("Error: Product not found.\n");
    return;
  }

  // Remove the product from the inventory
  for (int i = index; i < num_products - 1; i++) {
    inventory[i] = inventory[i + 1];
  }

  // Decrement the number of products in inventory
  num_products--;
}

// Function to print the inventory
void print_inventory() {
  // Print the header
  printf("Product Inventory\n");
  printf("---------------------------\n");
  printf("Name\t\tQuantity\tPrice\n");

  // Print each product in the inventory
  for (int i = 0; i < num_products; i++) {
    printf("%s\t\t%d\t\t%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
  }
}

// Main function
int main() {
  // Add some products to the inventory
  add_product("Apple", 10, 1.00);
  add_product("Orange", 15, 1.25);
  add_product("Banana", 20, 1.50);

  // Print the inventory
  print_inventory();

  // Remove a product from the inventory
  remove_product("Orange");

  // Print the inventory again
  print_inventory();

  return 0;
}