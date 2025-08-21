//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
  system("clear");
  int choice, item_num, quantity, total_price = 0, i = 0;
  char name[20];

  // Menu items
  char item_name[5][20] = {"Latte", "Cappuccino", "Americano", "Mocha", "Cappuccino Royale"};
  int item_price[5] = {200, 250, 180, 220, 300};

  // Welcome message
  printf("Welcome to the futuristic C Cafe!\n");

  // Get customer name
  printf("Please enter your name: ");
  scanf("%s", name);

  // Menu options
  printf("Please select an item: \n");
  for (i = 0; i < 5; i++)
  {
    printf("%d. %s - %d\n", i + 1, item_name[i], item_price[i]);
  }

  // Get item choice
  printf("Enter your item choice: ");
  scanf("%d", &choice);

  // Get item quantity
  printf("Enter the quantity of your item: ");
  scanf("%d", &quantity);

  // Calculate total price
  total_price = item_price[choice - 1] * quantity;

  // Order confirmation
  printf("Your order: %s, %d, %d\n", item_name[choice - 1], quantity, total_price);

  // Thank you message
  printf("Thank you for visiting the C Cafe, %s! Come again soon!\n", name);

  // Total price display
  printf("Total price: %d\n", total_price);

  return 0;
}