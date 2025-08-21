//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a product
struct Product {
  char name[256];
  int quantity;
  float price;
};

// Function to add a product to the inventory
void addProduct(struct Product *inventory, char *name, int quantity, float price) {
  // Add the product to the inventory
  strcpy(inventory->name, name);
  inventory->quantity = quantity;
  inventory->price = price;

  // Print the product information
  printf("Product added: %s\n", inventory->name);
  printf("Quantity: %d\n", inventory->quantity);
  printf("Price: %.2f\n", inventory->price);
}

// Function to remove a product from the inventory
void removeProduct(struct Product *inventory, char *name) {
  // Remove the product from the inventory
  strcpy(inventory->name, "");
  inventory->quantity = 0;
  inventory->price = 0.0;

  // Print the product information
  printf("Product removed: %s\n", name);
}

// Function to display the inventory
void displayInventory(struct Product *inventory) {
  // Display the inventory information
  printf("Inventory:\n");
  printf("Name: %s\n", inventory->name);
  printf("Quantity: %d\n", inventory->quantity);
  printf("Price: %.2f\n", inventory->price);
}

int main() {
  // Initialize the inventory
  struct Product inventory;

  // Add a product to the inventory
  addProduct(&inventory, "Apple", 10, 10.0);

  // Remove a product from the inventory
  removeProduct(&inventory, "Apple");

  // Display the inventory
  displayInventory(&inventory);

  return 0;
}