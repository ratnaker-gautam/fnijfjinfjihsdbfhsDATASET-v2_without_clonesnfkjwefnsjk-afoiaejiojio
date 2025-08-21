//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
  char name[50];
  int quantity;
  float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {}
  items[i] = item;
}

void displayItems() {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
  }
}

void updateQuantity(char* name, int quantity) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = quantity;
    }
  }
}

void removeItem(char* name) {
  int i = 0;
  for (; items[i].name[0] != '\0'; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].name[0] = '\0';
    }
  }
}

int main() {
  Item item1 = {"Paracetamol", 10, 5.0};
  addItem(item1);

  Item item2 = {"Ibuprofen", 5, 6.0};
  addItem(item2);

  Item item3 = {"Acetaminophen", 7, 4.0};
  addItem(item3);

  displayItems();

  updateQuantity("Paracetamol", 15);

  removeItem("Ibuprofen");

  displayItems();

  return 0;
}