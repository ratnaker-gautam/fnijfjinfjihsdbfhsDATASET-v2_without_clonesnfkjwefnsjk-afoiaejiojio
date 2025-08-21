//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: enthusiastic
// C Medical Store Management System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define structs for products and customers
typedef struct {
  int id;
  char name[256];
  float price;
  int quantity;
} Product;

typedef struct {
  int id;
  char name[256];
  char phone[20];
  char address[256];
} Customer;

// Define a function to add a new product to the system
void addProduct(Product* products, int* numProducts, char* name, float price, int quantity) {
  // Check if the product already exists
  for (int i = 0; i < *numProducts; i++) {
    if (strcmp(products[i].name, name) == 0) {
      printf("Product already exists.\n");
      return;
    }
  }

  // Add the new product to the list
  products[*numProducts].id = *numProducts + 1;
  strcpy(products[*numProducts].name, name);
  products[*numProducts].price = price;
  products[*numProducts].quantity = quantity;
  *numProducts += 1;
}

// Define a function to add a new customer to the system
void addCustomer(Customer* customers, int* numCustomers, char* name, char* phone, char* address) {
  // Check if the customer already exists
  for (int i = 0; i < *numCustomers; i++) {
    if (strcmp(customers[i].name, name) == 0) {
      printf("Customer already exists.\n");
      return;
    }
  }

  // Add the new customer to the list
  customers[*numCustomers].id = *numCustomers + 1;
  strcpy(customers[*numCustomers].name, name);
  strcpy(customers[*numCustomers].phone, phone);
  strcpy(customers[*numCustomers].address, address);
  *numCustomers += 1;
}

// Define a function to purchase a product from the system
void purchaseProduct(Product* products, int numProducts, Customer* customers, int numCustomers, int productID, int customerID) {
  // Find the product and customer with the given IDs
  Product* product = NULL;
  Customer* customer = NULL;
  for (int i = 0; i < numProducts; i++) {
    if (products[i].id == productID) {
      product = &products[i];
    }
  }
  for (int i = 0; i < numCustomers; i++) {
    if (customers[i].id == customerID) {
      customer = &customers[i];
    }
  }

  // Check if the product and customer exist
  if (product == NULL || customer == NULL) {
    printf("Invalid product or customer ID.\n");
    return;
  }

  // Check if the product is out of stock
  if (product->quantity == 0) {
    printf("Product is out of stock.\n");
    return;
  }

  // Deduct the product quantity and print the receipt
  product->quantity -= 1;
  printf("Product ID: %d\n", productID);
  printf("Customer ID: %d\n", customerID);
  printf("Name: %s\n", product->name);
  printf("Price: $%.2f\n", product->price);
  printf("Quantity: %d\n", product->quantity);
  printf("Total: $%.2f\n", product->price * product->quantity);
}

int main() {
  // Define the products and customers
  Product products[100];
  int numProducts = 0;
  Customer customers[100];
  int numCustomers = 0;

  // Add some products to the system
  addProduct(products, &numProducts, "Apple", 0.50, 10);
  addProduct(products, &numProducts, "Banana", 0.25, 20);
  addProduct(products, &numProducts, "Orange", 0.35, 30);

  // Add some customers to the system
  addCustomer(customers, &numCustomers, "John", "555-1234", "123 Main St");
  addCustomer(customers, &numCustomers, "Jane", "555-5678", "456 Elm St");

  // Purchase a product from the system
  purchaseProduct(products, numProducts, customers, numCustomers, 1, 1);

  return 0;
}