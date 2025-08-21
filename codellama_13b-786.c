//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: active
// Cafe Billing System
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to store the customer information
struct Customer {
  char name[20];
  char address[50];
  int phone_number;
};

// Structure to store the menu items
struct MenuItem {
  char name[20];
  int price;
};

// Structure to store the order details
struct Order {
  struct Customer customer;
  struct MenuItem menu_item;
  int quantity;
  float total_cost;
};

// Function to calculate the total cost of the order
float calculate_total_cost(struct Order order) {
  return order.menu_item.price * order.quantity;
}

// Function to print the order details
void print_order_details(struct Order order) {
  printf("Customer: %s\n", order.customer.name);
  printf("Address: %s\n", order.customer.address);
  printf("Phone Number: %d\n", order.customer.phone_number);
  printf("Menu Item: %s\n", order.menu_item.name);
  printf("Quantity: %d\n", order.quantity);
  printf("Total Cost: %f\n", order.total_cost);
}

int main() {
  // Create a menu item structure
  struct MenuItem menu_item = {"Coffee", 50};

  // Create a customer structure
  struct Customer customer = {"John Doe", "123 Main St", 1234567890};

  // Create an order structure
  struct Order order = {customer, menu_item, 2, 0};

  // Calculate the total cost of the order
  order.total_cost = calculate_total_cost(order);

  // Print the order details
  print_order_details(order);

  return 0;
}