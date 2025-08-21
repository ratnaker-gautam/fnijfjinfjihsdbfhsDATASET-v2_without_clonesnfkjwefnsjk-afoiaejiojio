//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[50];
  int quantity;
  float price;
} Item;

typedef struct {
  int num_items;
  Item items[100];
} Order;

typedef struct {
  int num_orders;
  Order orders[100];
  float total_amount;
} Cafe;

Cafe cafe;

void add_item(Order *order, char *name, int quantity, float price) {
  strcpy(order->items[order->num_items].name, name);
  order->items[order->num_items].quantity = quantity;
  order->items[order->num_items].price = price;
  order->num_items++;
}

void add_order(Cafe *cafe, Order *order) {
  cafe->orders[cafe->num_orders] = *order;
  cafe->num_orders++;
  cafe->total_amount += order->items[0].price * order->items[0].quantity;
}

void print_order(Order order) {
  for (int i = 0; i < order.num_items; i++) {
    printf("%s\t%d\t%.2f\n", order.items[i].name, order.items[i].quantity, order.items[i].price);
  }
}

void print_cafe(Cafe cafe) {
  for (int i = 0; i < cafe.num_orders; i++) {
    printf("Order %d:\n", i + 1);
    print_order(cafe.orders[i]);
    printf("\n");
  }
  printf("Total amount: %.2f\n", cafe.total_amount);
}

int main() {
  Order order1;
  order1.num_items = 0;
  add_item(&order1, "Coffee", 1, 1.50);
  add_item(&order1, "Tea", 1, 1.25);

  Order order2;
  order2.num_items = 0;
  add_item(&order2, "Cake", 1, 2.50);

  Cafe cafe;
  cafe.num_orders = 0;
  cafe.total_amount = 0.0;
  add_order(&cafe, &order1);
  add_order(&cafe, &order2);

  print_cafe(cafe);

  return 0;
}