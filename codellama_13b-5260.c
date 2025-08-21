//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: protected
/*
 * A unique C Cafe Billing System example program in a protected style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 32
#define MAX_ITEM_NAME_LEN 64
#define MAX_ITEM_COUNT 10

// Structure to represent a cafe item
typedef struct {
  char name[MAX_ITEM_NAME_LEN];
  float price;
} Item;

// Structure to represent a customer
typedef struct {
  char name[MAX_NAME_LEN];
  int item_count;
  Item items[MAX_ITEM_COUNT];
} Customer;

// Function to add a new item to a customer's order
void add_item(Customer *cust, const char *item_name, float price) {
  // Check if the customer has already reached the maximum number of items
  if (cust->item_count == MAX_ITEM_COUNT) {
    printf("Maximum number of items reached\n");
    return;
  }

  // Add the new item to the customer's order
  strcpy(cust->items[cust->item_count].name, item_name);
  cust->items[cust->item_count].price = price;
  cust->item_count++;
}

// Function to print a customer's order
void print_order(const Customer *cust) {
  // Print the customer's name and total order amount
  printf("Customer: %s\n", cust->name);
  float total = 0;
  for (int i = 0; i < cust->item_count; i++) {
    total += cust->items[i].price;
    printf("Item: %s (%.2f)\n", cust->items[i].name, cust->items[i].price);
  }
  printf("Total: %.2f\n", total);
}

int main() {
  // Create a customer
  Customer customer = {"John Doe", 0};

  // Add items to the customer's order
  add_item(&customer, "Coffee", 2.50);
  add_item(&customer, "Croissant", 3.50);
  add_item(&customer, "Cappuccino", 4.50);

  // Print the customer's order
  print_order(&customer);

  return 0;
}