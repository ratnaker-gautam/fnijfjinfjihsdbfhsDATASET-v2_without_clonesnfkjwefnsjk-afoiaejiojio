//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: thoughtful
/*
 * Product Inventory System
 *
 * This program allows you to add, remove, and modify products in an inventory.
 * It also allows you to view the current inventory and calculate the total cost of all products.
 */

#include <stdio.h>
#include <stdlib.h>

// Define a structure to represent a product
struct Product {
  char name[50];
  int quantity;
  double cost;
};

// Define an array to store the inventory
struct Product inventory[100];
int num_products = 0;

// Function to add a product to the inventory
void addProduct(struct Product product) {
  inventory[num_products] = product;
  num_products++;
}

// Function to remove a product from the inventory
void removeProduct(int index) {
  // Shift all products after the given index to the left
  for (int i = index; i < num_products - 1; i++) {
    inventory[i] = inventory[i + 1];
  }
  num_products--;
}

// Function to modify a product in the inventory
void modifyProduct(int index, struct Product product) {
  inventory[index] = product;
}

// Function to view the inventory
void viewInventory() {
  for (int i = 0; i < num_products; i++) {
    printf("%s (%d) - $%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].cost);
  }
}

// Function to calculate the total cost of all products
double calculateTotalCost() {
  double total = 0;
  for (int i = 0; i < num_products; i++) {
    total += inventory[i].quantity * inventory[i].cost;
  }
  return total;
}

int main() {
  // Add some products to the inventory
  struct Product product1 = {"Apple", 5, 0.5};
  struct Product product2 = {"Orange", 10, 0.25};
  struct Product product3 = {"Banana", 15, 0.1};
  addProduct(product1);
  addProduct(product2);
  addProduct(product3);

  // Modify a product in the inventory
  struct Product modifiedProduct = {"Apple", 10, 0.5};
  modifyProduct(0, modifiedProduct);

  // Remove a product from the inventory
  removeProduct(1);

  // View the inventory
  viewInventory();

  // Calculate the total cost of all products
  double totalCost = calculateTotalCost();
  printf("Total cost: $%.2f\n", totalCost);

  return 0;
}