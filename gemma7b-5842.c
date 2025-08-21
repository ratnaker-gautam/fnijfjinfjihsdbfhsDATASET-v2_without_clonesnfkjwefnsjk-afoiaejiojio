//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

struct item {
  char name[20];
  int quantity;
  double price;
};

struct item items[MAX_ITEMS];

void update_item(char *name, int quantity, double price)
{
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, name) == 0) {
      items[i].quantity = quantity;
      items[i].price = price;
      return;
    }
  }

  // Item not found, add new item
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      strcpy(items[i].name, name);
      items[i].quantity = quantity;
      items[i].price = price;
      return;
    }
  }

  // Should never reach here
  printf("Error: Inventory full!");
  exit(1);
}

int main()
{
  update_item("Foo", 10, 10.0);
  update_item("Bar", 5, 20.0);
  update_item("Baz", 2, 30.0);

  for (int i = 0; i < MAX_ITEMS; i++) {
    printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
  }

  return 0;
}