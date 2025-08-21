//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ORDERS 10
#define MAX_ITEMS 20

typedef struct Order {
  char name[50];
  int items[MAX_ITEMS];
  int quantity[MAX_ITEMS];
  float total_cost;
} Order;

Order orders[MAX_ORDERS];

void calculate_order_cost(Order *order) {
  int i = 0;
  order->total_cost = 0.0f;
  for (i = 0; i < order->quantity[i] && order->items[i] != '\0'; i++) {
    order->total_cost += order->quantity[i] * item_cost(order->items[i]);
  }
}

void item_cost(char item) {
  switch (item) {
    case 'a':
      return 10.0f;
    case 'b':
      return 20.0f;
    case 'c':
      return 30.0f;
    default:
      return 0.0f;
  }
}

int main() {
  int i = 0;
  char item;
  Order *order = &orders[i];

  // Create a new order
  order->name[0] = '\0';

  // Add items to the order
  printf("Enter item name (a, b, c, or q): ");
  scanf("%c", &item);

  // While the item is not 'q', add it to the order
  while (item != 'q') {
    printf("Enter quantity: ");
    scanf("%d", &order->quantity[i]);
    order->items[i] = item;
    i++;

    printf("Enter item name (a, b, c, or q): ");
    scanf("%c", &item);
  }

  // Calculate the order cost
  calculate_order_cost(order);

  // Print the order cost
  printf("Total cost: $%.2f", order->total_cost);

  return 0;
}