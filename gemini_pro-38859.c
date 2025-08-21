//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Sherlock's medical store inventory
typedef struct {
  char name[50];
  int quantity;
  float price;
} Medicine;

// Elementary, my dear Watson!
int main() {
  // Initialize the medical store
  Medicine inventory[100];
  int num_medicines = 0;

  // Welcome to 221B Baker Street
  printf("Welcome to Sherlock Holmes' Medical Store.\n");

  // Add some essential supplies
  strcpy(inventory[num_medicines].name, "Morphine");
  inventory[num_medicines].quantity = 10;
  inventory[num_medicines].price = 5.0;
  num_medicines++;

  strcpy(inventory[num_medicines].name, "Cocaine");
  inventory[num_medicines].quantity = 5;
  inventory[num_medicines].price = 10.0;
  num_medicines++;

  strcpy(inventory[num_medicines].name, "Laudanum");
  inventory[num_medicines].quantity = 15;
  inventory[num_medicines].price = 3.0;
  num_medicines++;

  // Handle inquiries
  char input[50];
  while (1) {
    printf("\nWhat medical supplies do you seek, my dear client? (Enter 'quit' to exit)\n");
    scanf("%s", input);

    if (strcmp(input, "quit") == 0) {
      break;
    }

    // Search the inventory for the medicine
    int found = 0;
    for (int i = 0; i < num_medicines; i++) {
      if (strcmp(inventory[i].name, input) == 0) {
        printf("Ah, yes! We have some %s in stock.\n", inventory[i].name);
        printf("Quantity: %d\n", inventory[i].quantity);
        printf("Price: %.2f\n", inventory[i].price);
        found = 1;

        // Handle purchases
        int quantity;
        printf("How many units would you like to purchase?\n");
        scanf("%d", &quantity);

        if (quantity <= inventory[i].quantity) {
          printf("Excellent! Your total is %.2f.\n", quantity * inventory[i].price);
          inventory[i].quantity -= quantity;
        } else {
          printf("My dear fellow, we do not have that many in stock.\n");
        }

        break;
      }
    }

    if (!found) {
      printf("I am sorry, but we do not have any %s in stock.\n", input);
    }
  }

  // Farewell, my dear Watson
  printf("\nThank you for your patronage. Come again soon!\n");

  return 0;
}