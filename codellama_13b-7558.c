//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: excited
// C Product Inventory System Example Program
// Inspired by the exciting world of superheroes!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a product
typedef struct {
  int id;
  char name[50];
  int quantity;
} Product;

// Function to add a new product to the inventory
void addProduct(Product *inventory, int inventorySize, Product newProduct) {
  inventory[inventorySize] = newProduct;
}

// Function to remove a product from the inventory
void removeProduct(Product *inventory, int inventorySize, int productId) {
  for (int i = 0; i < inventorySize; i++) {
    if (inventory[i].id == productId) {
      inventory[i] = inventory[inventorySize - 1];
      break;
    }
  }
}

// Function to display the inventory
void displayInventory(Product *inventory, int inventorySize) {
  printf("Product Inventory:\n");
  for (int i = 0; i < inventorySize; i++) {
    printf("%d. %s (%d)\n", inventory[i].id, inventory[i].name, inventory[i].quantity);
  }
}

// Main function
int main() {
  // Create an inventory with 10 products
  Product inventory[10];
  int inventorySize = 0;

  // Add products to the inventory
  addProduct(&inventory, inventorySize, (Product){1, "Super Soaker", 50});
  addProduct(&inventory, inventorySize, (Product){2, "Super Sword", 20});
  addProduct(&inventory, inventorySize, (Product){3, "Super Shield", 30});
  addProduct(&inventory, inventorySize, (Product){4, "Super Suit", 40});
  addProduct(&inventory, inventorySize, (Product){5, "Super Helmet", 50});

  // Display the inventory
  displayInventory(inventory, inventorySize);

  // Remove a product from the inventory
  removeProduct(&inventory, inventorySize, 3);

  // Display the updated inventory
  displayInventory(inventory, inventorySize);

  return 0;
}