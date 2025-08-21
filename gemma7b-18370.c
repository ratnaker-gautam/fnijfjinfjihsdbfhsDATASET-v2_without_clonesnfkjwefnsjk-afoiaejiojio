//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

void main() {
  int inventory[100] = {0};
  char name[50];
  int quantity;
  float price;
  int i = 0;

  printf("Welcome to the C Medical Store Management System!\n");

  // Loop to add items to the inventory
  while (1) {
    printf("Enter the name of the item: ");
    scanf("%s", name);

    printf("Enter the quantity of the item: ");
    scanf("%d", &quantity);

    printf("Enter the price of the item: ");
    scanf("%f", &price);

    inventory[i] = quantity;
    i++;

    printf("Do you want to add another item? (Y/N): ");
    char answer;
    scanf("%c", &answer);

    if (answer == 'N') {
      break;
    }
  }

  // Loop to display the inventory
  printf("Here is your inventory:\n");
  for (i = 0; i < i; i++) {
    printf("%s: %d units, $%.2f per unit\n", name[i], inventory[i], price);
  }

  // Calculate total cost of inventory
  float total_cost = 0;
  for (i = 0; i < i; i++) {
    total_cost += inventory[i] * price;
  }

  // Display total cost of inventory
  printf("Total cost of inventory: $%.2f\n", total_cost);

  return 0;
}