//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Declare the menu items and their prices
char menu[10][20] = {"Coffee", "Tea", "Soda", "Juice", "Water", "Sandwich", "Salad", "Soup", "Cookie", "Cake"};
float prices[10] = {1.50, 1.25, 1.00, 1.25, 0.75, 4.50, 5.00, 4.00, 1.00, 2.50};

// Function to print the menu
void printMenu() {
  printf("Welcome to the Cafe! Here's our menu:\n");
  for (int i = 0; i < 10; i++) {
    printf("%d. %s - $%.2f\n", i + 1, menu[i], prices[i]);
  }
  printf("\n");
}

// Function to get the order from the customer
void getOrder(int *order, int *quantity) {
  int item;
  int numItems = 0;
  char cont = 'y';

  while (cont == 'y') {
    printf("What would you like to order? (enter the item number): ");
    scanf("%d", &item);

    if (item < 1 || item > 10) {
      printf("Invalid item number. Please enter a valid item number.\n");
    } else {
      printf("How many would you like? ");
      scanf("%d", &quantity[numItems]);
      order[numItems] = item - 1;
      numItems++;

      printf("Would you like to order anything else? (y/n): ");
      scanf(" %c", &cont);
    }
  }
}

// Function to calculate the total bill
float calculateBill(int *order, int *quantity) {
  float total = 0.0;

  for (int i = 0; i < 10; i++) {
    total += prices[order[i]] * quantity[i];
  }

  return total;
}

// Function to print the receipt
void printReceipt(int *order, int *quantity, float total) {
  printf("\nHere is your receipt:\n");
  for (int i = 0; i < 10; i++) {
    if (quantity[i] > 0) {
      printf("%d %s - $%.2f\n", quantity[i], menu[order[i]], prices[order[i]] * quantity[i]);
    }
  }
  printf("Total: $%.2f\n", total);
}

// Main function
int main() {
  int order[10];
  int quantity[10];
  float total;

  // Print the menu
  printMenu();

  // Get the order from the customer
  getOrder(order, quantity);

  // Calculate the total bill
  total = calculateBill(order, quantity);

  // Print the receipt
  printReceipt(order, quantity, total);

  return 0;
}