//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define MAX_ITEMS 20

typedef struct Customer {
  char name[20];
  int tableNo;
  double totalAmount;
} Customer;

typedef struct Item {
  char name[20];
  double price;
  int quantity;
} Item;

Customer customers[MAX_CUSTOMERS];
Item items[MAX_ITEMS];

void generateBill() {
  int i, j;
  double totalAmount = 0;

  for (i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].totalAmount > 0) {
      printf("Customer: %s, Table No: %d\n", customers[i].name, customers[i].tableNo);
      printf("Total Amount: $%.2lf\n", customers[i].totalAmount);

      for (j = 0; j < MAX_ITEMS; j++) {
        if (items[j].quantity > 0 && items[j].name[0] == customers[i].name[0]) {
          printf("Item: %s, Price: $%.2lf, Quantity: %d\n", items[j].name, items[j].price, items[j].quantity);
          totalAmount += items[j].price * items[j].quantity;
        }
      }

      printf("------------------------------------------------------------\n");
    }
  }

  printf("Total Bill: $%.2lf\n", totalAmount);
}

int main() {
  generateBill();

  return 0;
}