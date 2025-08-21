//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
  char name[20];
  int quantity;
  float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char* name, int quantity, float price) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++);
  items[i].name[0] = '\0';
  strcpy(items[i].name, name);
  items[i].quantity = quantity;
  items[i].price = price;
}

int getItemQuantity(char* name) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    if (strcmp(items[i].name, name) == 0) {
      return items[i].quantity;
    }
  }
  return -1;
}

float getItemPrice(char* name) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    if (strcmp(items[i].name, name) == 0) {
      return items[i].price;
    }
  }
  return -1;
}

int main() {
  addItem("Apple", 10, 2.5);
  addItem("Banana", 5, 3.0);
  addItem("Orange", 7, 2.0);

  int quantity = getItemQuantity("Apple");
  printf("Quantity of Apple: %d\n", quantity);

  float price = getItemPrice("Banana");
  printf("Price of Banana: %f\n", price);

  return 0;
}