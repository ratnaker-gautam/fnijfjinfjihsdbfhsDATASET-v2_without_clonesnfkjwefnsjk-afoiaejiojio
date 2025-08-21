//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Structure to store item details
struct Item {
  int item_code;
  char item_name[50];
  float item_price;
};

// Structure to store order details
struct Order {
  int order_id;
  int item_code;
  int quantity;
  float total_price;
};

// Function to create a new item
struct Item *create_item(int item_code, char *item_name, float item_price) {
  struct Item *item = (struct Item *)malloc(sizeof(struct Item));
  item->item_code = item_code;
  strcpy(item->item_name, item_name);
  item->item_price = item_price;
  return item;
}

// Function to create a new order
struct Order *create_order(int order_id, int item_code, int quantity) {
  struct Order *order = (struct Order *)malloc(sizeof(struct Order));
  order->order_id = order_id;
  order->item_code = item_code;
  order->quantity = quantity;
  return order;
}

// Function to calculate total price of an order
float calculate_total_price(struct Order *order, struct Item *item) {
  float total_price = order->quantity * item->item_price;
  return total_price;
}

// Function to print the bill
void print_bill(struct Order *order, struct Item *item) {
  printf("\n-------------------------------------------------\n");
  printf("Order ID: %d\n", order->order_id);
  printf("Item Code: %d\n", item->item_code);
  printf("Item Name: %s\n", item->item_name);
  printf("Quantity: %d\n", order->quantity);
  printf("Total Price: %.2f\n", calculate_total_price(order, item));
  printf("-------------------------------------------------\n");
}

// Main function
int main() {
  // Array to store items
  struct Item items[3] = {
    {1, "Coffee", 10.0},
    {2, "Tea", 8.0},
    {3, "Cake", 12.0}
  };

  // Array to store orders
  struct Order orders[2] = {
    {101, 1, 2},
    {102, 2, 1}
  };

  // Print the bill for each order
  for (int i = 0; i < 2; i++) {
    struct Item *item = &items[orders[i].item_code - 1];
    print_bill(&orders[i], item);
  }

  return 0;
}