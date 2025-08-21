//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  char name[50];
  int quantity;
  float price;
} Item;

typedef struct {
  int num_items;
  Item items[10];
} Order;

int main() {
  int num_orders;
  printf("Enter the number of orders: ");
  scanf("%d", &num_orders);

  Order orders[num_orders];

  for (int i = 0; i < num_orders; i++) {
    printf("Enter the number of items in order %d: ", i + 1);
    scanf("%d", &orders[i].num_items);

    for (int j = 0; j < orders[i].num_items; j++) {
      printf("Enter the name of item %d: ", j + 1);
      scanf("%s", orders[i].items[j].name);

      printf("Enter the quantity of item %d: ", j + 1);
      scanf("%d", &orders[i].items[j].quantity);

      printf("Enter the price of item %d: ", j + 1);
      scanf("%f", &orders[i].items[j].price);
    }
  }

  // Calculate the total price of each order
  float total_prices[num_orders];
  for (int i = 0; i < num_orders; i++) {
    float total_price = 0;
    for (int j = 0; j < orders[i].num_items; j++) {
      total_price += orders[i].items[j].quantity * orders[i].items[j].price;
    }
    total_prices[i] = total_price;
  }

  // Calculate the average total price
  float avg_total_price = 0;
  for (int i = 0; i < num_orders; i++) {
    avg_total_price += total_prices[i];
  }
  avg_total_price /= num_orders;

  // Print the total price of each order
  for (int i = 0; i < num_orders; i++) {
    printf("The total price of order %d is: %.2f\n", i + 1, total_prices[i]);
  }

  // Print the average total price
  printf("The average total price of all orders is: %.2f\n", avg_total_price);

  return 0;
}