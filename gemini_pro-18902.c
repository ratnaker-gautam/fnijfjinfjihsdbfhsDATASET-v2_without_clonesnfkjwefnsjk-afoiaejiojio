//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in an order
#define MAX_ITEMS 10

// Define the menu items
struct MenuItem {
  char name[50];
  float price;
};

// Define the order structure
struct Order {
  int num_items;
  struct MenuItem items[MAX_ITEMS];
  float total_price;
};

// Function to create a new menu item
struct MenuItem create_menu_item(char *name, float price) {
  struct MenuItem item;
  strcpy(item.name, name);
  item.price = price;
  return item;
}

// Function to create a new order
struct Order create_order() {
  struct Order order;
  order.num_items = 0;
  order.total_price = 0.0;
  return order;
}

// Function to add an item to an order
void add_item_to_order(struct Order *order, struct MenuItem item) {
  order->items[order->num_items] = item;
  order->num_items++;
  order->total_price += item.price;
}

// Function to print an order
void print_order(struct Order order) {
  printf("Order Summary:\n");
  for (int i = 0; i < order.num_items; i++) {
    printf("%s: $%.2f\n", order.items[i].name, order.items[i].price);
  }
  printf("Total Price: $%.2f\n", order.total_price);
}

// Main function
int main() {
  // Create the menu
  struct MenuItem menu_items[] = {
    create_menu_item("Coffee", 2.50),
    create_menu_item("Tea", 1.50),
    create_menu_item("Muffin", 3.00),
    create_menu_item("Scone", 2.00),
    create_menu_item("Cookie", 1.00),
  };

  // Create an order
  struct Order order = create_order();

  // Add items to the order
  add_item_to_order(&order, menu_items[0]);
  add_item_to_order(&order, menu_items[2]);
  add_item_to_order(&order, menu_items[4]);

  // Print the order
  print_order(order);

  return 0;
}