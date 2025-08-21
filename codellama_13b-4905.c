//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: dynamic
// Inventory system in C

#include <stdio.h>
#include <stdlib.h>

// Struct to represent a product
typedef struct {
  int id;
  char name[20];
  float price;
  int quantity;
} Product;

// Struct to represent a customer
typedef struct {
  int id;
  char name[20];
  float balance;
} Customer;

// Function to add a product to the inventory
void addProduct(Product *inventory, int n, Product p) {
  inventory[n] = p;
}

// Function to remove a product from the inventory
void removeProduct(Product *inventory, int n) {
  inventory[n].quantity = 0;
}

// Function to update the price of a product
void updatePrice(Product *inventory, int n, float price) {
  inventory[n].price = price;
}

// Function to update the quantity of a product
void updateQuantity(Product *inventory, int n, int quantity) {
  inventory[n].quantity = quantity;
}

// Function to print the inventory
void printInventory(Product *inventory, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d: %s (%d, %.2f)\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
  }
}

// Function to print the customer list
void printCustomers(Customer *customers, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d: %s (%.2f)\n", customers[i].id, customers[i].name, customers[i].balance);
  }
}

int main() {
  // Initialize the inventory
  Product inventory[10];
  int n = 0;

  // Initialize the customers
  Customer customers[10];
  int m = 0;

  // Add some products to the inventory
  addProduct(inventory, n++, (Product){1, "Apple", 0.5, 10});
  addProduct(inventory, n++, (Product){2, "Orange", 0.7, 20});
  addProduct(inventory, n++, (Product){3, "Banana", 0.3, 30});
  addProduct(inventory, n++, (Product){4, "Grapes", 0.4, 40});

  // Add some customers
  customers[m++] = (Customer){1, "John", 100};
  customers[m++] = (Customer){2, "Jane", 50};
  customers[m++] = (Customer){3, "Bob", 200};
  customers[m++] = (Customer){4, "Alice", 150};

  // Print the inventory
  printInventory(inventory, n);

  // Print the customer list
  printCustomers(customers, m);

  // Update the price of an item
  updatePrice(inventory, 0, 0.6);

  // Update the quantity of an item
  updateQuantity(inventory, 1, 10);

  // Remove an item from the inventory
  removeProduct(inventory, 2);

  // Print the inventory again
  printInventory(inventory, n);

  return 0;
}