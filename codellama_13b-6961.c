//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: Sherlock Holmes
// Medical Store Management System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Defining constants
#define MAX_ITEMS 100
#define MAX_NAME_LEN 30
#define MAX_DESC_LEN 100
#define MAX_QUANTITY 100
#define MAX_PRICE 1000

// Structure to store information of a product
struct product {
  char name[MAX_NAME_LEN];
  char description[MAX_DESC_LEN];
  int quantity;
  int price;
};

// Structure to store information of a customer
struct customer {
  char name[MAX_NAME_LEN];
  char address[MAX_NAME_LEN];
  char phone_number[MAX_NAME_LEN];
};

// Function to add a product to the inventory
void add_product(struct product* inventory, int* num_items, char* name, char* description, int quantity, int price) {
  if (*num_items < MAX_ITEMS) {
    strcpy(inventory[*num_items].name, name);
    strcpy(inventory[*num_items].description, description);
    inventory[*num_items].quantity = quantity;
    inventory[*num_items].price = price;
    *num_items += 1;
  }
}

// Function to search for a product in the inventory
struct product* search_product(struct product* inventory, int num_items, char* name) {
  for (int i = 0; i < num_items; i++) {
    if (strcmp(inventory[i].name, name) == 0) {
      return &inventory[i];
    }
  }
  return NULL;
}

// Function to update the quantity of a product in the inventory
void update_quantity(struct product* inventory, int num_items, char* name, int quantity) {
  struct product* product = search_product(inventory, num_items, name);
  if (product != NULL) {
    product->quantity = quantity;
  }
}

// Function to calculate the total price of a purchase
int calculate_total_price(struct product* inventory, int num_items, int quantity) {
  int total_price = 0;
  for (int i = 0; i < num_items; i++) {
    total_price += inventory[i].price * quantity;
  }
  return total_price;
}

// Function to add a customer to the database
void add_customer(struct customer* customers, int* num_customers, char* name, char* address, char* phone_number) {
  if (*num_customers < MAX_ITEMS) {
    strcpy(customers[*num_customers].name, name);
    strcpy(customers[*num_customers].address, address);
    strcpy(customers[*num_customers].phone_number, phone_number);
    *num_customers += 1;
  }
}

// Function to search for a customer in the database
struct customer* search_customer(struct customer* customers, int num_customers, char* name) {
  for (int i = 0; i < num_customers; i++) {
    if (strcmp(customers[i].name, name) == 0) {
      return &customers[i];
    }
  }
  return NULL;
}

int main() {
  // Initialize the inventory
  struct product inventory[MAX_ITEMS];
  int num_items = 0;
  add_product(&inventory, &num_items, "Penicillin", "Antibiotic", 100, 50);
  add_product(&inventory, &num_items, "Band-Aid", "First aid", 50, 20);
  add_product(&inventory, &num_items, "Tylenol", "Pain reliever", 100, 30);

  // Initialize the customer database
  struct customer customers[MAX_ITEMS];
  int num_customers = 0;
  add_customer(&customers, &num_customers, "John Doe", "123 Main St", "555-555-5555");
  add_customer(&customers, &num_customers, "Jane Doe", "456 Elm St", "555-555-5556");

  // Process a purchase
  struct customer* customer = search_customer(customers, num_customers, "John Doe");
  struct product* product = search_product(inventory, num_items, "Penicillin");
  int quantity = 10;
  int total_price = calculate_total_price(inventory, num_items, quantity);
  update_quantity(inventory, num_items, product->name, product->quantity - quantity);

  // Print the receipt
  printf("Customer: %s\n", customer->name);
  printf("Product: %s\n", product->name);
  printf("Quantity: %d\n", quantity);
  printf("Total Price: %d\n", total_price);

  return 0;
}