//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_CUSTOMERS 5

typedef struct Item {
  char name[50];
  float price;
  int quantity;
} Item;

typedef struct Customer {
  char name[50];
  int customer_id;
  float total_spent;
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

void add_item(Item item) {
  int i = 0;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      items[i] = item;
      break;
    }
  }
}

void add_customer(Customer customer) {
  int i = 0;
  for (i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].name[0] == '\0') {
      customers[i] = customer;
      break;
    }
  }
}

void calculate_total(Customer customer) {
  float total = 0.0;
  int i = 0;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] != '\0') {
      int item_quantity = items[i].quantity;
      total += items[i].price * item_quantity;
    }
  }
  customer.total_spent = total;
}

void print_bill(Customer customer) {
  printf("----------------------------------------------------------------\n");
  printf("Customer Name: %s\n", customer.name);
  printf("Customer ID: %d\n", customer.customer_id);
  printf("Total Spent: %.2f\n", customer.total_spent);
  printf("----------------------------------------------------------------\n");
}

int main() {
  Item item1 = {"Coffee", 2.50, 5};
  Item item2 = {"Tea", 3.00, 2};
  Item item3 = {"Juice", 2.00, 3};

  Customer customer1 = {"John Doe", 1, 0.0};
  Customer customer2 = {"Jane Doe", 2, 0.0};

  add_item(item1);
  add_item(item2);
  add_item(item3);

  add_customer(customer1);
  add_customer(customer2);

  calculate_total(customer1);
  calculate_total(customer2);

  print_bill(customer1);
  print_bill(customer2);

  return 0;
}