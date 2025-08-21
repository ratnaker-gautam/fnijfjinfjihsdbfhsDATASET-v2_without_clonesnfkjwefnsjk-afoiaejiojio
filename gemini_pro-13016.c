//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int item_code;
  char item_name[50];
  float item_price;
} Item;

typedef struct {
  int order_id;
  char customer_name[50];
  Item items[50];
  int num_items;
  float total_price;
} Order;

// Function to create a new item
Item create_item(int code, char *name, float price) {
  Item item;
  item.item_code = code;
  strcpy(item.item_name, name);
  item.item_price = price;
  return item;
}

// Function to create a new order
Order create_order(int id, char *name) {
  Order order;
  order.order_id = id;
  strcpy(order.customer_name, name);
  order.num_items = 0;
  order.total_price = 0.0;
  return order;
}

// Function to add an item to an order
void add_item_to_order(Order *order, Item item) {
  order->items[order->num_items] = item;
  order->num_items++;
  order->total_price += item.item_price;
}

// Function to print an order
void print_order(Order order) {
  printf("Order ID: %d\n", order.order_id);
  printf("Customer Name: %s\n", order.customer_name);
  printf("Items:\n");
  for (int i = 0; i < order.num_items; i++) {
    printf("  %d %s %.2f\n", order.items[i].item_code, order.items[i].item_name, order.items[i].item_price);
  }
  printf("Total Price: %.2f\n", order.total_price);
}

int main() {
  // Create a menu of items
  Item items[] = {
    create_item(1, "Espresso", 2.50),
    create_item(2, "Cappuccino", 3.00),
    create_item(3, "Latte", 3.50),
    create_item(4, "Mocha", 4.00),
    create_item(5, "Americano", 2.00)
  };

  // Create a new order
  Order order = create_order(1, "John Smith");

  // Add items to the order
  add_item_to_order(&order, items[0]);
  add_item_to_order(&order, items[2]);
  add_item_to_order(&order, items[4]);

  // Print the order
  print_order(order);

  return 0;
}