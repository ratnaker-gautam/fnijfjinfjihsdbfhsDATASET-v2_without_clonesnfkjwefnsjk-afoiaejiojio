//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a customer order
typedef struct {
  int id;
  char* name;
  float total;
  int items[10];
  int num_items;
} Order;

// Function to print an order
void print_order(Order* order) {
  printf("Order ID: %d\n", order->id);
  printf("Name: %s\n", order->name);
  printf("Total: %.2f\n", order->total);
  printf("Items:\n");
  for (int i = 0; i < order->num_items; i++) {
    printf("%d. %d\n", i + 1, order->items[i]);
  }
}

// Function to calculate the total cost of an order
float calculate_total(Order* order) {
  float total = 0;
  for (int i = 0; i < order->num_items; i++) {
    total += order->items[i];
  }
  return total;
}

int main() {
  // Create an array to store orders
  Order orders[10];

  // Fill the orders array with data
  for (int i = 0; i < 10; i++) {
    orders[i].id = i + 1;
    orders[i].name = "Customer";
    orders[i].total = 0;
    orders[i].num_items = 0;
  }

  // Simulate orders being placed
  for (int i = 0; i < 10; i++) {
    // Print the current order
    print_order(&orders[i]);

    // Add an item to the order
    orders[i].items[orders[i].num_items] = i + 1;
    orders[i].num_items++;

    // Calculate the total cost of the order
    orders[i].total = calculate_total(&orders[i]);

    // Print the updated order
    print_order(&orders[i]);
  }

  return 0;
}