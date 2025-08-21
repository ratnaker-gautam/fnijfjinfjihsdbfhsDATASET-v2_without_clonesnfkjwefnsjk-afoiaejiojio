//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structures
struct Product {
  char name[50];
  int quantity;
};

struct Order {
  char customer[50];
  struct Product products[10];
  int num_products;
};

struct Inventory {
  struct Product products[100];
  int num_products;
};

// Function prototypes
void addProduct(struct Inventory *inv, struct Product product);
void removeProduct(struct Inventory *inv, char *product_name);
void displayInventory(struct Inventory inv);
void processOrder(struct Order *order, struct Inventory *inv);

// Main function
int main() {
  // Initialize inventory
  struct Inventory inv = {0};

  // Add products to inventory
  struct Product p1 = {"Laptop", 10};
  struct Product p2 = {"Phone", 20};
  struct Product p3 = {"Tablet", 30};
  addProduct(&inv, p1);
  addProduct(&inv, p2);
  addProduct(&inv, p3);

  // Create orders
  struct Order o1 = {"John Doe", {{0}}};
  struct Order o2 = {"Jane Doe", {{0}}};
  o1.products[0] = p1;
  o1.products[1] = p2;
  o1.num_products = 2;
  o2.products[0] = p2;
  o2.products[1] = p3;
  o2.num_products = 2;

  // Process orders
  processOrder(&o1, &inv);
  processOrder(&o2, &inv);

  // Display inventory
  displayInventory(inv);

  return 0;
}

// Function definitions
void addProduct(struct Inventory *inv, struct Product product) {
  inv->products[inv->num_products] = product;
  inv->num_products++;
}

void removeProduct(struct Inventory *inv, char *product_name) {
  for (int i = 0; i < inv->num_products; i++) {
    if (strcmp(inv->products[i].name, product_name) == 0) {
      inv->products[i] = inv->products[inv->num_products - 1];
      inv->num_products--;
      break;
    }
  }
}

void displayInventory(struct Inventory inv) {
  printf("Inventory:\n");
  for (int i = 0; i < inv.num_products; i++) {
    printf("%s: %d\n", inv.products[i].name, inv.products[i].quantity);
  }
}

void processOrder(struct Order *order, struct Inventory *inv) {
  for (int i = 0; i < order->num_products; i++) {
    removeProduct(inv, order->products[i].name);
  }
  printf("Order processed successfully!\n");
}