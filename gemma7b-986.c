//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

void surreal_billing_system()
{
  int num_items = 0;
  float total_cost = 0.0f;

  // Create an array of surreal items
  char *items[] = {"Surreal Coffee", "Minotaur Muffin", "Quantum Quesadilla", "Whimsical Whiff", "Dreamsicle Delight"};

  // Loop through the items
  for (int i = 0; i < 5; i++)
  {
    // Prompt the customer to select an item
    printf("Choose item: %s ", items[i]);

    int item_choice = scanf("%d");

    // Calculate the cost of the item
    float item_cost = 0.0f;
    switch (item_choice)
    {
      case 1:
        item_cost = 5.0f;
        break;
      case 2:
        item_cost = 7.50f;
        break;
      case 3:
        item_cost = 3.25f;
        break;
      case 4:
        item_cost = 4.75f;
        break;
      case 5:
        item_cost = 6.25f;
        break;
    }

    // Add the item cost to the total cost
    total_cost += item_cost;

    // Increment the number of items
    num_items++;
  }

  // Calculate the tax
  float tax = total_cost * 0.1f;

  // Calculate the total amount due
  float total_amount_due = total_cost + tax;

  // Print the bill
  printf("\n-------------------\n");
  printf("Bill\n");
  printf("-------------------\n");
  printf("Number of items: %d\n", num_items);
  printf("Total cost: $%.2f\n", total_cost);
  printf("Tax: $%.2f\n", tax);
  printf("Total amount due: $%.2f\n", total_amount_due);
  printf("\nThank you for your visit!\n");
}

int main()
{
  surreal_billing_system();

  return 0;
}