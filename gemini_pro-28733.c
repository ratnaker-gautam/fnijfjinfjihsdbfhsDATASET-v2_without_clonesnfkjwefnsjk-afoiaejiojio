//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  int quantity;
  float price;
} Item;

typedef struct {
  char *name;
  Item *items;
  int num_items;
} Order;

void print_menu() {
  printf("Item\t\t\tPrice\n");
  printf("-----\t\t\t------\n");
  printf("Coffee\t\t\t$2.00\n");
  printf("Tea\t\t\t$1.50\n");
  printf("Cake\t\t\t$3.00\n");
  printf("Muffin\t\t\t$2.50\n");
}

Order *create_order(char *name) {
  Order *order = malloc(sizeof(Order));
  order->name = name;
  order->items = NULL;
  order->num_items = 0;
  return order;
}

void add_item(Order *order, Item *item) {
  order->items = realloc(order->items, (order->num_items + 1) * sizeof(Item));
  order->items[order->num_items++] = *item;
}

float calculate_total(Order *order) {
  float total = 0.0;
  for (int i = 0; i < order->num_items; i++) {
    total += order->items[i].price * order->items[i].quantity;
  }
  return total;
}

void print_order(Order *order) {
  printf("Order for %s:\n", order->name);
  printf("Item\t\t\tQuantity\tPrice\n");
  printf("-----\t\t\t--------\t------\n");
  for (int i = 0; i < order->num_items; i++) {
    printf("%s\t\t\t%d\t\t$%.2f\n", order->items[i].name, order->items[i].quantity, order->items[i].price);
  }
  printf("Total:\t\t\t\t\t$%.2f\n", calculate_total(order));
}

int main() {
  print_menu();

  Order *order = create_order("John Smith");

  Item coffee = {"Coffee", 2, 2.00};
  Item tea = {"Tea", 1, 1.50};
  Item cake = {"Cake", 1, 3.00};
  Item muffin = {"Muffin", 2, 2.50};

  add_item(order, &coffee);
  add_item(order, &tea);
  add_item(order, &cake);
  add_item(order, &muffin);

  print_order(order);

  return 0;
}