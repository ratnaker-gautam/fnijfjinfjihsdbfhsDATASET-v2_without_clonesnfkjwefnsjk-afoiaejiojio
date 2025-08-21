//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the menu items
struct MenuItem {
  char name[50];
  float price;
};

// Define the order
struct Order {
  int quantity;
  struct MenuItem *item;
};

// Define the customer
struct Customer {
  char name[50];
  struct Order *orders;
  int num_orders;
};

// Initialize the menu
struct MenuItem menu_items[] = {
  {"Coffee", 2.50},
  {"Tea", 1.50},
  {"Cake", 3.00},
  {"Muffin", 2.00},
  {"Sandwich", 4.50},
};

// Initialize the orders
struct Order orders[] = {
  {1, &menu_items[0]},
  {2, &menu_items[1]},
  {1, &menu_items[2]},
};

// Initialize the customers
struct Customer customers[] = {
  {"John Doe", orders, 3},
  {"Jane Doe", orders, 2},
};

// Calculate the total price of an order
float calculate_total(struct Order *order) {
  return order->quantity * order->item->price;
}

// Calculate the total price of a customer's order
float calculate_customer_total(struct Customer *customer) {
  float total = 0;
  for (int i = 0; i < customer->num_orders; i++) {
    total += calculate_total(&customer->orders[i]);
  }
  return total;
}

// Print the order
void print_order(struct Order *order) {
  printf("%d %s %.2f\n", order->quantity, order->item->name, calculate_total(order));
}

// Print the customer's order
void print_customer_order(struct Customer *customer) {
  printf("Customer: %s\n", customer->name);
  for (int i = 0; i < customer->num_orders; i++) {
    print_order(&customer->orders[i]);
  }
  printf("Total: %.2f\n", calculate_customer_total(customer));
}

// Main function
int main() {
  // Print the menu
  printf("Menu:\n");
  for (int i = 0; i < sizeof(menu_items) / sizeof(struct MenuItem); i++) {
    printf("%s %.2f\n", menu_items[i].name, menu_items[i].price);
  }

  // Print the orders
  printf("\nOrders:\n");
  for (int i = 0; i < sizeof(orders) / sizeof(struct Order); i++) {
    print_order(&orders[i]);
  }

  // Print the customer's orders
  printf("\nCustomer Orders:\n");
  for (int i = 0; i < sizeof(customers) / sizeof(struct Customer); i++) {
    print_customer_order(&customers[i]);
  }

  return 0;
}