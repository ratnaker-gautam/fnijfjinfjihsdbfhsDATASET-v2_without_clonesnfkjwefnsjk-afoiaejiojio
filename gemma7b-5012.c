//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NUMBER 10
#define MAX_CUSTOMER_NAME_LENGTH 20

typedef struct Item {
  char name[50];
  int quantity;
  float price;
} Item;

typedef struct Customer {
  char name[MAX_CUSTOMER_NAME_LENGTH];
  int customer_id;
  float total_amount;
} Customer;

Item items[MAX_ITEM_NUMBER];
Customer customers[MAX_CUSTOMER_NAME_LENGTH];

void addItem(Item item) {
  int i = 0;
  for (; i < MAX_ITEM_NUMBER; i++) {
    if (items[i].name[0] == '\0') {
      strcpy(items[i].name, item.name);
      items[i].quantity = item.quantity;
      items[i].price = item.price;
      return;
    }
  }
  printf("Error: Item list is full.\n");
}

void addCustomer(Customer customer) {
  int i = 0;
  for (; i < MAX_CUSTOMER_NAME_LENGTH; i++) {
    if (customers[i].name[0] == '\0') {
      strcpy(customers[i].name, customer.name);
      customers[i].customer_id = customer.customer_id;
      customers[i].total_amount = customer.total_amount;
      return;
    }
  }
  printf("Error: Customer list is full.\n");
}

void calculateTotalAmount(Customer customer) {
  int i = 0;
  for (; i < MAX_ITEM_NUMBER; i++) {
    if (strcmp(items[i].name, customer.name) == 0) {
      customer.total_amount += items[i].quantity * items[i].price;
    }
  }
}

void printInvoice(Customer customer) {
  printf("------------------------------------------------------------------------\n");
  printf("Invoice\n");
  printf("Customer Name: %s\n", customer.name);
  printf("Customer ID: %d\n", customer.customer_id);
  printf("Total Amount: %.2f\n", customer.total_amount);
  printf("------------------------------------------------------------------------\n");
}

int main() {
  Item item1 = {"Coffee", 10, 5.0};
  Item item2 = {"Tea", 5, 3.0};
  Item item3 = {"Juice", 7, 4.0};

  Customer customer1 = {"John Doe", 1, 0.0};
  Customer customer2 = {"Jane Doe", 2, 0.0};

  addItem(item1);
  addItem(item2);
  addItem(item3);

  addCustomer(customer1);
  addCustomer(customer2);

  calculateTotalAmount(customer1);
  calculateTotalAmount(customer2);

  printInvoice(customer1);
  printInvoice(customer2);

  return 0;
}