//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: romantic
// romantic_cafe_billing.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_NAME_LEN 32
#define MAX_PRICE 10000

typedef struct {
  char name[MAX_NAME_LEN];
  int price;
} menu_item_t;

int main(void) {
  menu_item_t menu[MAX_ITEMS] = {
    { "Coffee", 500 },
    { "Tea", 300 },
    { "Cappuccino", 600 },
    { "Latte", 700 },
    { "Mocha", 800 }
  };

  int num_items = 0;
  int total = 0;
  char name[MAX_NAME_LEN];
  int price;

  printf("Welcome to the romantic cafe! What would you like to order?\n");
  while (num_items < MAX_ITEMS) {
    printf("Enter the name of the item you would like to order: ");
    scanf("%31s", name);

    for (int i = 0; i < MAX_ITEMS; i++) {
      if (strcmp(menu[i].name, name) == 0) {
        price = menu[i].price;
        total += price;
        printf("You have ordered %s for %d. Your total is now %d.\n", name, price, total);
        num_items++;
        break;
      }
    }

    if (strcmp(name, "done") == 0) {
      break;
    }
  }

  printf("Your final bill is %d.\n", total);

  return 0;
}