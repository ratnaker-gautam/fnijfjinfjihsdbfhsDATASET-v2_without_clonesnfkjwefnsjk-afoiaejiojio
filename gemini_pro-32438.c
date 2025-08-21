//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the cafe menu
struct Menu {
  int itemCode;
  char itemName[50];
  float itemPrice;
};

// Define the cafe menu items
struct Menu menu[] = {
  {101, "Regular Coffee", 2.50},
  {102, "Cappuccino", 3.00},
  {103, "Latte", 3.50},
  {104, "Espresso", 4.00},
  {105, "Americano", 3.50},
  {106, "Mocha", 4.50},
  {107, "Hot Chocolate", 2.50},
  {108, "Tea", 2.00},
  {109, "Smoothie", 3.50},
  {110, "Muffin", 2.00},
  {111, "Croissant", 3.00},
  {112, "Biscotti", 1.50},
};

// Declare the cafe order structure
struct Order {
  int itemCode;
  int quantity;
};

// Declare the cafe billing structure
struct Bill {
  struct Order orders[100];
  int numOrders;
  float totalAmount;
};

// Declare the cafe customer structure
struct Customer {
  char name[50];
  char phone[15];
  struct Bill bill;
};

// Function to display the cafe menu
void displayMenu() {
  printf("Welcome to our cafe! Here is our menu:\n");
  for (int i = 0; i < 12; i++) {
    printf("%d. %s - $%.2f\n", menu[i].itemCode, menu[i].itemName, menu[i].itemPrice);
  }
}

// Function to take the cafe order
void takeOrder(struct Customer *customer) {
  printf("Please enter your name: ");
  scanf("%s", customer->name);
  printf("Please enter your phone number: ");
  scanf("%s", customer->phone);
  printf("Please enter the item code and quantity for each item you want to order (enter -1 to finish):\n");
  int itemCode, quantity;
  do {
    printf("Item Code: ");
    scanf("%d", &itemCode);
    if (itemCode == -1) {
      break;
    }
    printf("Quantity: ");
    scanf("%d", &quantity);
    // Add the item to the order
    customer->bill.orders[customer->bill.numOrders].itemCode = itemCode;
    customer->bill.orders[customer->bill.numOrders].quantity = quantity;
    customer->bill.numOrders++;
  } while (itemCode != -1);
}

// Function to calculate the cafe bill
void calculateBill(struct Customer *customer) {
  // Calculate the total amount of the order
  for (int i = 0; i < customer->bill.numOrders; i++) {
    for (int j = 0; j < 12; j++) {
      if (customer->bill.orders[i].itemCode == menu[j].itemCode) {
        customer->bill.totalAmount += menu[j].itemPrice * customer->bill.orders[i].quantity;
      }
    }
  }
  // Add tax to the total amount
  customer->bill.totalAmount += customer->bill.totalAmount * 0.13;
}

// Function to print the cafe bill
void printBill(struct Customer *customer) {
  printf("\nHere is your bill:\n");
  printf("Name: %s\n", customer->name);
  printf("Phone: %s\n", customer->phone);
  printf("Item Code\tQuantity\tItem Name\tPrice\n");
  for (int i = 0; i < customer->bill.numOrders; i++) {
    for (int j = 0; j < 12; j++) {
      if (customer->bill.orders[i].itemCode == menu[j].itemCode) {
        printf("%d\t%d\t%s\t$%.2f\n", menu[j].itemCode, customer->bill.orders[i].quantity, menu[j].itemName, menu[j].itemPrice * customer->bill.orders[i].quantity);
      }
    }
  }
  printf("Total Amount: $%.2f\n", customer->bill.totalAmount);
}

// Main function
int main() {
  // Display the cafe menu
  displayMenu();

  // Take the cafe order
  struct Customer customer;
  takeOrder(&customer);

  // Calculate the cafe bill
  calculateBill(&customer);

  // Print the cafe bill
  printBill(&customer);

  return 0;
}