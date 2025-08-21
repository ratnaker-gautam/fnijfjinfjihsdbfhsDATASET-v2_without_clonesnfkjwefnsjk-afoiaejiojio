//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
  char name[20];
  float price;
  int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(char* name, float price, int quantity) {
  for(int i = 0; i < MAX_ITEMS; i++) {
    if(items[i].name[0] == '\0') {
      strcpy(items[i].name, name);
      items[i].price = price;
      items[i].quantity = quantity;
      return;
    }
  }
  printf("Error: Item limit reached.\n");
}

void displayItems() {
  for(int i = 0; i < MAX_ITEMS; i++) {
    if(items[i].name[0] != '\0') {
      printf("%s - %.2f (Q: %d)\n", items[i].name, items[i].price, items[i].quantity);
    }
  }
}

int calculateTotal() {
  float total = 0.0f;
  for(int i = 0; i < MAX_ITEMS; i++) {
    if(items[i].name[0] != '\0') {
      total += items[i].price * items[i].quantity;
    }
  }
  return total;
}

int main() {

  addItem("Coffee", 2.50, 5);
  addItem("Tea", 3.00, 2);
  addItem("Juice", 4.00, 3);

  displayItems();

  int total = calculateTotal();
  printf("Total: %.2f\n", total);

  return 0;
}