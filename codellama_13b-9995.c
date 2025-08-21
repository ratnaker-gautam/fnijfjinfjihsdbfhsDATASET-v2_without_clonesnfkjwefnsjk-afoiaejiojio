//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: protected
/*
 * C Cafe Billing System
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants
#define MAX_ITEMS 100
#define MAX_NAME_LEN 25
#define MAX_PRICE 100

// Define data structures
typedef struct {
  char name[MAX_NAME_LEN];
  double price;
} Item;

typedef struct {
  Item items[MAX_ITEMS];
  int num_items;
} Bill;

// Define functions
void addItem(Bill *bill, const char *name, double price) {
  if (bill->num_items >= MAX_ITEMS) {
    printf("Bill is full. Cannot add more items.\n");
    return;
  }

  strcpy(bill->items[bill->num_items].name, name);
  bill->items[bill->num_items].price = price;
  bill->num_items++;
}

void printBill(Bill *bill) {
  int i;

  printf("Bill:\n");
  for (i = 0; i < bill->num_items; i++) {
    printf("%d. %s - $%.2f\n", i + 1, bill->items[i].name, bill->items[i].price);
  }
}

void calculateTotal(Bill *bill, double *total) {
  int i;

  *total = 0.0;
  for (i = 0; i < bill->num_items; i++) {
    *total += bill->items[i].price;
  }
}

void generateReceipt(Bill *bill, double total) {
  time_t now = time(NULL);
  struct tm *timeinfo = localtime(&now);

  printf("Receipt for %s\n", bill->items[0].name);
  printf("Date: %s", asctime(timeinfo));
  printf("Total: $%.2f\n", total);
}

// Main function
int main() {
  Bill bill;
  double total;

  // Initialize bill
  bill.num_items = 0;

  // Add items to bill
  addItem(&bill, "Coffee", 3.00);
  addItem(&bill, "Croissant", 2.50);
  addItem(&bill, "Cappuccino", 4.00);

  // Print bill
  printBill(&bill);

  // Calculate total
  calculateTotal(&bill, &total);

  // Generate receipt
  generateReceipt(&bill, total);

  return 0;
}