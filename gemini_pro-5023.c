//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
  int id;
  char name[50];
  int quantity;
  float price;
} product;

// Declare the array of products
product products[MAX_PRODUCTS];

// Declare the number of products
int num_products = 0;

// Function to add a product to the inventory
void add_product(product product) {
  // Check if the array is full
  if (num_products == MAX_PRODUCTS) {
    printf("Error: The inventory is full.\n");
    return;
  }

  // Add the product to the array
  products[num_products] = product;

  // Increment the number of products
  num_products++;
}

// Function to delete a product from the inventory
void delete_product(int id) {
  // Find the product with the specified ID
  int index = -1;
  for (int i = 0; i < num_products; i++) {
    if (products[i].id == id) {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1) {
    printf("Error: The product with the specified ID was not found.\n");
    return;
  }

  // Delete the product from the array
  for (int i = index; i < num_products - 1; i++) {
    products[i] = products[i + 1];
  }

  // Decrement the number of products
  num_products--;
}

// Function to update a product in the inventory
void update_product(product product) {
  // Find the product with the specified ID
  int index = -1;
  for (int i = 0; i < num_products; i++) {
    if (products[i].id == product.id) {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1) {
    printf("Error: The product with the specified ID was not found.\n");
    return;
  }

  // Update the product in the array
  products[index] = product;
}

// Function to search for a product in the inventory
product* search_product(int id) {
  // Find the product with the specified ID
  for (int i = 0; i < num_products; i++) {
    if (products[i].id == id) {
      return &products[i];
    }
  }

  // Return NULL if the product was not found
  return NULL;
}

// Function to print the inventory
void print_inventory() {
  printf("Inventory:\n");
  printf("ID\tName\tQuantity\tPrice\n");
  for (int i = 0; i < num_products; i++) {
    printf("%d\t%s\t%d\t%.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
  }
}

// Main function
int main() {
  // Add some products to the inventory
  product product1 = { 1, "Product 1", 10, 10.00 };
  add_product(product1);
  product product2 = { 2, "Product 2", 20, 20.00 };
  add_product(product2);
  product product3 = { 3, "Product 3", 30, 30.00 };
  add_product(product3);

  // Print the inventory
  print_inventory();

  // Delete a product from the inventory
  delete_product(2);

  // Print the inventory
  print_inventory();

  // Update a product in the inventory
  product product4 = { 1, "Product 1", 50, 15.00 };
  update_product(product4);

  // Print the inventory
  print_inventory();

  // Search for a product in the inventory
  product* product5 = search_product(3);
  if (product5 != NULL) {
    printf("Product found: %d, %s, %d, %.2f\n", product5->id, product5->name, product5->quantity, product5->price);
  } else {
    printf("Product not found.\n");
  }

  return 0;
}