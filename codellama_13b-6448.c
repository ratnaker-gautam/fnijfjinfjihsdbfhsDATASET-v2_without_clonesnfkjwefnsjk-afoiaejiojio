//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_ORDERS 100
#define MAX_DELIVERIES 100

typedef struct {
  int id;
  char name[20];
  int quantity;
  int unit_price;
} Product;

typedef struct {
  int id;
  char customer_name[20];
  int product_id;
  int quantity;
  int delivery_date;
} Order;

typedef struct {
  int id;
  char delivery_location[20];
  int product_id;
  int quantity;
  int delivery_date;
} Delivery;

void add_product(Product *products, int *num_products, char *name, int quantity, int unit_price) {
  products[*num_products].id = *num_products;
  strcpy(products[*num_products].name, name);
  products[*num_products].quantity = quantity;
  products[*num_products].unit_price = unit_price;
  (*num_products)++;
}

void add_order(Order *orders, int *num_orders, char *customer_name, int product_id, int quantity, int delivery_date) {
  orders[*num_orders].id = *num_orders;
  strcpy(orders[*num_orders].customer_name, customer_name);
  orders[*num_orders].product_id = product_id;
  orders[*num_orders].quantity = quantity;
  orders[*num_orders].delivery_date = delivery_date;
  (*num_orders)++;
}

void add_delivery(Delivery *deliveries, int *num_deliveries, char *delivery_location, int product_id, int quantity, int delivery_date) {
  deliveries[*num_deliveries].id = *num_deliveries;
  strcpy(deliveries[*num_deliveries].delivery_location, delivery_location);
  deliveries[*num_deliveries].product_id = product_id;
  deliveries[*num_deliveries].quantity = quantity;
  deliveries[*num_deliveries].delivery_date = delivery_date;
  (*num_deliveries)++;
}

void print_products(Product *products, int num_products) {
  for (int i = 0; i < num_products; i++) {
    printf("Product %d: %s (%d units, $%d each)\n", products[i].id, products[i].name, products[i].quantity, products[i].unit_price);
  }
}

void print_orders(Order *orders, int num_orders) {
  for (int i = 0; i < num_orders; i++) {
    printf("Order %d: %s ordered %d units of product %d for delivery on %d\n", orders[i].id, orders[i].customer_name, orders[i].quantity, orders[i].product_id, orders[i].delivery_date);
  }
}

void print_deliveries(Delivery *deliveries, int num_deliveries) {
  for (int i = 0; i < num_deliveries; i++) {
    printf("Delivery %d: %s ordered %d units of product %d for delivery on %d\n", deliveries[i].id, deliveries[i].delivery_location, deliveries[i].quantity, deliveries[i].product_id, deliveries[i].delivery_date);
  }
}

int main() {
  Product products[MAX_PRODUCTS];
  Order orders[MAX_ORDERS];
  Delivery deliveries[MAX_DELIVERIES];

  int num_products = 0;
  int num_orders = 0;
  int num_deliveries = 0;

  add_product(products, &num_products, "Apples", 10, 5);
  add_product(products, &num_products, "Oranges", 15, 10);
  add_product(products, &num_products, "Bananas", 20, 15);

  add_order(orders, &num_orders, "John Doe", 0, 10, 10);
  add_order(orders, &num_orders, "Jane Doe", 1, 15, 12);
  add_order(orders, &num_orders, "Bob Smith", 2, 20, 14);

  add_delivery(deliveries, &num_deliveries, "New York", 0, 10, 10);
  add_delivery(deliveries, &num_deliveries, "Los Angeles", 1, 15, 12);
  add_delivery(deliveries, &num_deliveries, "Chicago", 2, 20, 14);

  print_products(products, num_products);
  print_orders(orders, num_orders);
  print_deliveries(deliveries, num_deliveries);

  return 0;
}