//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define BILLING_SYSTEM_MODE 1

typedef struct CoffeeOrder {
  char name[20];
  int quantity;
  double price;
} CoffeeOrder;

CoffeeOrder orders[100];

void initializeOrders() {
  for (int i = 0; i < 100; i++) {
    orders[i].name[0] = '\0';
    orders[i].quantity = 0;
    orders[i].price = 0.0;
  }
}

void addOrder(char *name, int quantity, double price) {
  for (int i = 0; i < 100; i++) {
    if (orders[i].name[0] == '\0') {
      strcpy(orders[i].name, name);
      orders[i].quantity = quantity;
      orders[i].price = price;
      return;
    }
  }

  printf("Error: Order list full.\n");
}

double calculateTotal() {
  double total = 0.0;
  for (int i = 0; i < 100; i++) {
    if (orders[i].name[0] != '\0') {
      total += orders[i].quantity * orders[i].price;
    }
  }

  return total;
}

void printOrders() {
  printf("Orders:\n");
  for (int i = 0; i < 100; i++) {
    if (orders[i].name[0] != '\0') {
      printf("%s - %d - %.2lf\n", orders[i].name, orders[i].quantity, orders[i].price);
    }
  }
}

int main() {
  initializeOrders();

  addOrder("Latte", 2, 3.5);
  addOrder("Cappuccino", 1, 4.0);
  addOrder("Americano", 3, 2.0);

  printOrders();

  double total = calculateTotal();
  printf("Total: %.2lf\n", total);

  return 0;
}