//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_PRODUCTS 100
#define MAX_STORES 100

typedef struct {
  char name[50];
  char address[100];
  char phone[20];
  int id;
} Customer;

typedef struct {
  char name[50];
  char description[100];
  double price;
  int id;
} Product;

typedef struct {
  char name[50];
  char address[100];
  int id;
} Store;

int main() {
  Customer customers[MAX_CUSTOMERS];
  Product products[MAX_PRODUCTS];
  Store stores[MAX_STORES];

  int num_customers = 0;
  int num_products = 0;
  int num_stores = 0;

  // Add customers
  customers[num_customers].id = 1;
  strcpy(customers[num_customers].name, "John Doe");
  strcpy(customers[num_customers].address, "123 Main St, Anytown USA");
  strcpy(customers[num_customers].phone, "555-1234");
  num_customers++;

  customers[num_customers].id = 2;
  strcpy(customers[num_customers].name, "Jane Doe");
  strcpy(customers[num_customers].address, "456 Elm St, Anytown USA");
  strcpy(customers[num_customers].phone, "555-5678");
  num_customers++;

  // Add products
  products[num_products].id = 1;
  strcpy(products[num_products].name, "Apple");
  strcpy(products[num_products].description, "A juicy red fruit");
  products[num_products].price = 0.5;
  num_products++;

  products[num_products].id = 2;
  strcpy(products[num_products].name, "Orange");
  strcpy(products[num_products].description, "A juicy orange fruit");
  products[num_products].price = 0.75;
  num_products++;

  products[num_products].id = 3;
  strcpy(products[num_products].name, "Banana");
  strcpy(products[num_products].description, "A yellow fruit");
  products[num_products].price = 0.25;
  num_products++;

  // Add stores
  stores[num_stores].id = 1;
  strcpy(stores[num_stores].name, "Anytown Grocery");
  strcpy(stores[num_stores].address, "123 Main St, Anytown USA");
  num_stores++;

  stores[num_stores].id = 2;
  strcpy(stores[num_stores].name, "Anytown Supermarket");
  strcpy(stores[num_stores].address, "456 Elm St, Anytown USA");
  num_stores++;

  // Print customers
  printf("Customers:\n");
  for (int i = 0; i < num_customers; i++) {
    printf("Name: %s\n", customers[i].name);
    printf("Address: %s\n", customers[i].address);
    printf("Phone: %s\n", customers[i].phone);
    printf("\n");
  }

  // Print products
  printf("Products:\n");
  for (int i = 0; i < num_products; i++) {
    printf("Name: %s\n", products[i].name);
    printf("Description: %s\n", products[i].description);
    printf("Price: %.2f\n", products[i].price);
    printf("\n");
  }

  // Print stores
  printf("Stores:\n");
  for (int i = 0; i < num_stores; i++) {
    printf("Name: %s\n", stores[i].name);
    printf("Address: %s\n", stores[i].address);
    printf("\n");
  }

  return 0;
}