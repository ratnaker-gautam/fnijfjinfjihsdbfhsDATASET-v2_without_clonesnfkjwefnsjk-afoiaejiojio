//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define MAX_ITEMS 20

typedef struct Customer {
  char name[20];
  int tableNo;
  double totalBill;
} Customer;

typedef struct Item {
  char name[20];
  double price;
  int quantity;
} Item;

Customer customers[MAX_CUSTOMERS];
Item items[MAX_ITEMS];

void calculateBill(Customer *customer, Item *item) {
  double itemTotal = item->price * item->quantity;
  customer->totalBill += itemTotal;
}

void printReceipt(Customer *customer) {
  printf("--------------------------------------------------------\n");
  printf("Customer Name: %s\n", customer->name);
  printf("Table No: %d\n", customer->tableNo);
  printf("Total Bill: %.2lf\n", customer->totalBill);
  printf("--------------------------------------------------------\n");
}

int main() {
  int i, j;
  Customer *customer = NULL;
  Item *item = NULL;

  // Create a customer
  customer = &customers[0];
  strcpy(customer->name, "John Doe");
  customer->tableNo = 1;

  // Create an item
  item = &items[0];
  strcpy(item->name, "Coffee");
  item->price = 2.50;
  item->quantity = 2;

  // Calculate the bill
  calculateBill(customer, item);

  // Print the receipt
  printReceipt(customer);

  return 0;
}