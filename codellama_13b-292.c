//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: accurate
// Cafe Billing System

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the struct for each order
struct order {
  char name[50];
  int price;
};

// Define the struct for each customer
struct customer {
  char name[50];
  struct order orders[10];
  int num_orders;
};

// Function to calculate the total bill for a customer
int calculate_bill(struct customer c) {
  int total = 0;
  for (int i = 0; i < c.num_orders; i++) {
    total += c.orders[i].price;
  }
  return total;
}

// Function to print the bill for a customer
void print_bill(struct customer c) {
  printf("Bill for %s:\n", c.name);
  for (int i = 0; i < c.num_orders; i++) {
    printf("  %s: $%d\n", c.orders[i].name, c.orders[i].price);
  }
  printf("Total: $%d\n", calculate_bill(c));
}

int main() {
  // Create an array of orders
  struct order orders[] = {
    {"Coffee", 3},
    {"Tea", 2},
    {"Sandwich", 5},
    {"Soda", 2},
    {"Pasta", 4},
    {"Salad", 3}
  };

  // Create an array of customers
  struct customer customers[] = {
    {"Alice", 3},
    {"Bob", 2},
    {"Charlie", 4},
    {"David", 1},
    {"Eve", 2}
  };

  // Loop through the customers and calculate their bills
  for (int i = 0; i < sizeof(customers) / sizeof(customers[0]); i++) {
    struct customer c = customers[i];
    c.num_orders = calculate_bill(c);
    print_bill(c);
  }

  return 0;
}