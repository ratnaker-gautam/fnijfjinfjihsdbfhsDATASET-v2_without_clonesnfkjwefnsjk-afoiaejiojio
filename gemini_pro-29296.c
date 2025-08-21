//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[50];
  int quantity;
  float price;
} item;

int main() {
  item menu[] = {
    {"Coffee", 1, 1.50},
    {"Tea", 2, 1.25},
    {"Juice", 3, 1.75},
    {"Sandwich", 4, 4.50},
    {"Salad", 5, 3.75},
    {"Cake", 6, 2.50}
  };

  int num_items = sizeof(menu) / sizeof(item);
  int order[num_items];

  printf("Welcome to the cafe!\n");
  for (int i = 0; i < num_items; i++) {
    printf("%d. %s - $%.2f\n", menu[i].quantity, menu[i].name, menu[i].price);
  }

  printf("Enter the numbers of the items you want to order, separated by spaces:\n");
  char input[100];
  fgets(input, 100, stdin);

  char *token = strtok(input, " ");
  while (token != NULL) {
    int item_num = atoi(token);
    if (item_num >= 1 && item_num <= num_items) {
      order[item_num - 1]++;
    }
    token = strtok(NULL, " ");
  }

  float total = 0;
  for (int i = 0; i < num_items; i++) {
    if (order[i] > 0) {
      total += order[i] * menu[i].price;
    }
  }

  printf("Your order:\n");
  for (int i = 0; i < num_items; i++) {
    if (order[i] > 0) {
      printf("%d %s - $%.2f\n", order[i], menu[i].name, order[i] * menu[i].price);
    }
  }

  printf("Total: $%.2f\n", total);

  return 0;
}