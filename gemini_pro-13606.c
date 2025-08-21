//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Product structure
typedef struct product {
  int id;
  char name[100];
  float price;
  int quantity;
} product_t;

// Inventory array
product_t inventory[100];

// Number of products in inventory
int num_products = 0;

// Add a product to the inventory
void add_product(product_t product) {
  // Check if the inventory is full
  if (num_products >= 100) {
    printf("Error: Inventory is full.\n");
    return;
  }

  // Add the product to the inventory
  inventory[num_products++] = product;
}

// Remove a product from the inventory
void remove_product(int id) {
  // Find the product in the inventory
  int index = -1;
  for (int i = 0; i < num_products; ++i) {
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
  for (int i = index; i < num_products - 1; ++i) {
    inventory[i] = inventory[i + 1];
  }

  --num_products;
}

// Find a product in the inventory
product_t* find_product(int id) {
  // Find the product in the inventory
  for (int i = 0; i < num_products; ++i) {
    if (inventory[i].id == id) {
      return &inventory[i];
    }
  }

  // Return NULL if the product was not found
  return NULL;
}

// Print the inventory
void print_inventory() {
  printf("Inventory:\n");
  for (int i = 0; i < num_products; ++i) {
    printf("%d %s %.2f %d\n", inventory[i].id, inventory[i].name, inventory[i].price, inventory[i].quantity);
  }
}

// Main function
int main() {
  // Add some products to the inventory
  product_t product1 = {1, "Product 1", 10.00, 10};
  add_product(product1);
  product_t product2 = {2, "Product 2", 20.00, 20};
  add_product(product2);
  product_t product3 = {3, "Product 3", 30.00, 30};
  add_product(product3);

  // Print the inventory
  print_inventory();

  // Remove a product from the inventory
  remove_product(2);

  // Print the inventory
  print_inventory();

  // Find a product in the inventory
  product_t* product = find_product(1);
  if (product != NULL) {
    printf("Product found:\n%d %s %.2f %d\n", product->id, product->name, product->price, product->quantity);
  } else {
    printf("Product not found.\n");
  }

  return 0;
}