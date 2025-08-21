//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
  char *name;
  int price;
  int quantity;
} item_t;

typedef struct {
  item_t items[MAX_ITEMS];
  int num_items;
  int total_price;
} bill_t;

void add_item(bill_t *bill, char *name, int price, int quantity) {
  if (bill->num_items >= MAX_ITEMS) {
    printf("Error: Too many items in bill.\n");
    return;
  }

  item_t *item = &bill->items[bill->num_items++];
  item->name = strdup(name);
  item->price = price;
  item->quantity = quantity;

  bill->total_price += price * quantity;
}

void print_bill(bill_t *bill) {
  printf("CyberCafe Billing System\n");
  printf("==========================\n");
  printf("Items:\n");
  for (int i = 0; i < bill->num_items; i++) {
    item_t *item = &bill->items[i];
    printf("  - %s x %d = %d\n", item->name, item->quantity, item->price * item->quantity);
  }
  printf("Total: %d\n", bill->total_price);
}

int main() {
  bill_t bill;
  memset(&bill, 0, sizeof(bill));

  add_item(&bill, "Coffee", 5, 2);
  add_item(&bill, "Tea", 3, 1);
  add_item(&bill, "Sandwich", 7, 1);
  add_item(&bill, "Chips", 2, 1);

  print_bill(&bill);

  return 0;
}