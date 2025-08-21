//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a customer's order
typedef struct Order {
  char name[20];
  char item[50];
  int quantity;
  float price;
} Order;

// Create an array of orders
Order orders[100];

// Function to calculate the total cost of an order
float calculateTotalCost(Order order) {
  return order.quantity * order.price;
}

// Function to print an order
void printOrder(Order order) {
  printf("Name: %s\n", order.name);
  printf("Item: %s\n", order.item);
  printf("Quantity: %d\n", order.quantity);
  printf("Price: %.2f\n", order.price);
  printf("Total Cost: %.2f\n", calculateTotalCost(order));
  printf("\n");
}

// Function to add an order to the array
void addOrder(Order order) {
  int i = 0;
  for (i = 0; i < 100; i++) {
    if (orders[i].name[0] == '\0') {
      orders[i] = order;
      return;
    }
  }
  printf("Error: the array is full\n");
}

int main() {
  Order order;
  order.name[0] = '\0';
  order.item[0] = '\0';
  order.quantity = 0;
  order.price = 0.0f;

  // Add some orders to the array
  addOrder(order);
  addOrder(order);
  addOrder(order);

  // Print the orders
  printOrder(orders[0]);
  printOrder(orders[1]);
  printOrder(orders[2]);

  return 0;
}