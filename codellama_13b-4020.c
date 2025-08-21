//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 30

// Struct to represent an item
typedef struct {
  char name[MAX_NAME_LEN];
  int price;
} item;

// Struct to represent a customer
typedef struct {
  char name[MAX_NAME_LEN];
  int bill;
  int items[MAX_ITEMS];
} customer;

// Function to add an item to the bill
void addItem(customer *cust, char *name, int price) {
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(cust->items[i], name) == 0) {
      cust->bill += price;
      return;
    }
  }
  cust->bill += price;
  strcpy(cust->items[i], name);
}

// Function to print the bill
void printBill(customer *cust) {
  printf("Customer: %s\n", cust->name);
  printf("Bill: $%d\n", cust->bill);
  printf("Items:\n");
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(cust->items[i], "") != 0) {
      printf("  %s\n", cust->items[i]);
    }
  }
}

// Main function
int main() {
  customer cust;
  strcpy(cust.name, "John Doe");
  cust.bill = 0;
  strcpy(cust.items[0], "");

  addItem(&cust, "Coffee", 5);
  addItem(&cust, "Donut", 2);
  addItem(&cust, "Coffee", 5);
  addItem(&cust, "Donut", 2);
  addItem(&cust, "Coffee", 5);
  addItem(&cust, "Donut", 2);

  printBill(&cust);

  return 0;
}