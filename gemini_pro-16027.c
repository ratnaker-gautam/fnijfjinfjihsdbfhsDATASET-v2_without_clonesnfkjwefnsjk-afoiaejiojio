//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME_LENGTH 50

typedef struct {
  char name[MAX_ITEM_NAME_LENGTH];
  int quantity;
  float price;
} item_t;

typedef struct {
  item_t items[MAX_ITEMS];
  int num_items;
  float total_price;
} bill_t;

void add_item(bill_t *bill, char *name, int quantity, float price) {
  if (bill->num_items == MAX_ITEMS) {
    printf("Error: maximum number of items reached.\n");
    return;
  }

  strcpy(bill->items[bill->num_items].name, name);
  bill->items[bill->num_items].quantity = quantity;
  bill->items[bill->num_items].price = price;

  bill->num_items++;
  bill->total_price += quantity * price;
}

void remove_item(bill_t *bill, int index) {
  if (index < 0 || index >= bill->num_items) {
    printf("Error: invalid item index.\n");
    return;
  }

  for (int i = index; i < bill->num_items - 1; i++) {
    bill->items[i] = bill->items[i + 1];
  }

  bill->num_items--;
  bill->total_price -= bill->items[index].quantity * bill->items[index].price;
}

void print_bill(bill_t *bill) {
  printf("Cafe Billing System\n");
  printf("--------------------\n");

  for (int i = 0; i < bill->num_items; i++) {
    printf("%-20s %3d %6.2f\n", bill->items[i].name, bill->items[i].quantity, bill->items[i].price);
  }

  printf("--------------------\n");
  printf("Total: %.2f\n", bill->total_price);
}

int main() {
  bill_t bill;
  bill.num_items = 0;
  bill.total_price = 0.0;

  add_item(&bill, "Coffee", 2, 2.50);
  add_item(&bill, "Tea", 1, 1.75);
  add_item(&bill, "Cake", 1, 3.00);

  print_bill(&bill);

  remove_item(&bill, 1);

  print_bill(&bill);

  return 0;
}