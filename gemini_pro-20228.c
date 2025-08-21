//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct {
  char *name;
  float price;
  int quantity;
} Item;

typedef struct {
  Item items[MAX_ITEMS];
  int num_items;
  float total_price;
} Bill;

void add_item(Bill *bill, Item item) {
  if (bill->num_items >= MAX_ITEMS) {
    printf("Error: Bill is full.\n");
    return;
  }

  bill->items[bill->num_items++] = item;
}

void print_bill(Bill *bill) {
  printf("Bill:\n");
  for (int i = 0; i < bill->num_items; i++) {
    printf("%s: %d x %.2f = %.2f\n",
           bill->items[i].name,
           bill->items[i].quantity,
           bill->items[i].price,
           bill->items[i].quantity * bill->items[i].price);
  }

  printf("Total: %.2f\n", bill->total_price);
}

int main() {
  Bill bill;
  bill.num_items = 0;
  bill.total_price = 0.0;

  // Add some items to the bill.
  add_item(&bill, (Item){"Coffee", 2.50, 2});
  add_item(&bill, (Item){"Tea", 1.50, 1});
  add_item(&bill, (Item){"Cake", 3.00, 1});

  // Print the bill.
  print_bill(&bill);

  return 0;
}