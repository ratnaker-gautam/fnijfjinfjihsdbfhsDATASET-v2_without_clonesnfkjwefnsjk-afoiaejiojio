//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
typedef struct Product {
  int id;
  char name[50];
  int quantity;
  float price;
} Product;

// Array of products
Product products[100];

// Number of products in the inventory
int num_products = 0;

// Function to add a product to the inventory
void add_product(Product product) {
  // Check if the inventory is full
  if (num_products == 100) {
    printf("Inventory is full!\n");
    return;
  }

  // Add the product to the inventory
  products[num_products] = product;
  num_products++;
}

// Function to remove a product from the inventory
void remove_product(int id) {
  // Find the product in the inventory
  int index = -1;
  for (int i = 0; i < num_products; i++) {
    if (products[i].id == id) {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1) {
    printf("Product not found!\n");
    return;
  }

  // Remove the product from the inventory
  for (int i = index; i < num_products - 1; i++) {
    products[i] = products[i + 1];
  }

  // Decrement the number of products in the inventory
  num_products--;
}

// Function to update a product in the inventory
void update_product(Product product) {
  // Find the product in the inventory
  int index = -1;
  for (int i = 0; i < num_products; i++) {
    if (products[i].id == product.id) {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1) {
    printf("Product not found!\n");
    return;
  }

  // Update the product in the inventory
  products[index] = product;
}

// Function to print the inventory
void print_inventory() {
  printf("Inventory:\n");
  printf("--------------------------------------------------------\n");
  printf("| ID | Name | Quantity | Price |\n");
  printf("--------------------------------------------------------\n");
  for (int i = 0; i < num_products; i++) {
    printf("| %d | %s | %d | %.2f |\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
  }
  printf("--------------------------------------------------------\n");
}

// Main function
int main() {
  // Add some products to the inventory
  Product product1 = {1, "Apple", 10, 1.50};
  Product product2 = {2, "Orange", 5, 2.00};
  Product product3 = {3, "Banana", 20, 1.00};
  add_product(product1);
  add_product(product2);
  add_product(product3);

  // Print the inventory
  print_inventory();

  // Remove a product from the inventory
  remove_product(2);

  // Print the inventory
  printf("\nInventory after removing product 2:\n");
  print_inventory();

  // Update a product in the inventory
  product1.quantity = 20;
  update_product(product1);

  // Print the inventory
  printf("\nInventory after updating product 1:\n");
  print_inventory();

  return 0;
}