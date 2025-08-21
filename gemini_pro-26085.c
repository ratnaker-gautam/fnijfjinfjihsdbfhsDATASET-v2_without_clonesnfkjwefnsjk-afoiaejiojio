//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the menu items and their prices
char menu[][20] = {"Coffee", "Tea", "Soda", "Water", "Sandwich", "Salad", "Soup"};
float prices[] = {1.50, 1.00, 1.25, 0.75, 4.50, 5.00, 3.00};

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Function to print the menu
void print_menu() {
  printf("Menu:\n");
  for (int i = 0; i < sizeof(menu) / sizeof(menu[0]); i++) {
    printf("%d. %s - $%.2f\n", i + 1, menu[i], prices[i]);
  }
}

// Function to get the user's order
int get_order() {
  int item;
  printf("Enter the number of the item you want to order: ");
  scanf("%d", &item);
  return item;
}

// Function to calculate the total cost of the order
float calculate_total(int items[], int quantities[]) {
  float total = 0.0;
  for (int i = 0; i < MAX_ITEMS; i++) {
    total += prices[items[i]] * quantities[items[i]];
  }
  return total;
}

// Function to print the receipt
void print_receipt(int items[], int quantities[], float total) {
  printf("Receipt:\n");
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (quantities[items[i]] > 0) {
      printf("%d. %s - $%.2f x %d = $%.2f\n", i + 1, menu[items[i]], prices[items[i]], quantities[items[i]], prices[items[i]] * quantities[items[i]]);
    }
  }
  printf("Total: $%.2f\n", total);
}

// Main function
int main() {
  // Print the menu
  print_menu();

  // Get the user's order
  int items[MAX_ITEMS];
  int quantities[MAX_ITEMS];
  for (int i = 0; i < MAX_ITEMS; i++) {
    items[i] = -1;
    quantities[i] = 0;
  }
  int item;
  int quantity;
  do {
    item = get_order();
    if (item >= 1 && item <= sizeof(menu) / sizeof(menu[0])) {
      printf("Enter the quantity: ");
      scanf("%d", &quantity);
      items[item - 1] = item - 1;
      quantities[item - 1] = quantity;
    } else if (item == 0) {
      break;
    } else {
      printf("Invalid item number. Please enter a number between 1 and %d, or 0 to exit.\n", sizeof(menu) / sizeof(menu[0]));
    }
  } while (1);

  // Calculate the total cost of the order
  float total = calculate_total(items, quantities);

  // Print the receipt
  print_receipt(items, quantities, total);

  return 0;
}