//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

struct item {
  char name[20];
  float price;
};

struct order {
  int item_count;
  struct item items[10];
  float total_price;
};

struct customer {
  char name[20];
  struct order orders[10];
  int order_count;
};

void add_item(struct order *order, char *name, float price) {
  order->item_count++;
  strcpy(order->items[order->item_count - 1].name, name);
  order->items[order->item_count - 1].price = price;
}

void calculate_total_price(struct order *order) {
  order->total_price = 0;
  for (int i = 0; i < order->item_count; i++) {
    order->total_price += order->items[i].price;
  }
}

void print_order(struct order *order) {
  printf("Order:\n");
  for (int i = 0; i < order->item_count; i++) {
    printf("%s: %f\n", order->items[i].name, order->items[i].price);
  }
  printf("Total: %f\n", order->total_price);
}

void print_customer(struct customer *customer) {
  printf("Customer:\n");
  printf("Name: %s\n", customer->name);
  for (int i = 0; i < customer->order_count; i++) {
    print_order(&customer->orders[i]);
  }
}

int main() {
  struct customer customers[10];
  strcpy(customers[0].name, "John Doe");
  strcpy(customers[1].name, "Jane Doe");
  strcpy(customers[2].name, "Bob Smith");

  customers[0].order_count = 2;
  customers[1].order_count = 1;
  customers[2].order_count = 3;

  add_item(&customers[0].orders[0], "Coffee", 3.00);
  add_item(&customers[0].orders[0], "Donut", 2.50);
  add_item(&customers[0].orders[1], "Sandwich", 5.00);
  add_item(&customers[1].orders[0], "Tea", 2.00);
  add_item(&customers[2].orders[0], "Coffee", 3.00);
  add_item(&customers[2].orders[0], "Sandwich", 5.00);
  add_item(&customers[2].orders[0], "Donut", 2.50);

  for (int i = 0; i < 3; i++) {
    calculate_total_price(&customers[i].orders[0]);
  }

  print_customer(&customers[0]);
  print_customer(&customers[1]);
  print_customer(&customers[2]);

  return 0;
}