//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum number of items and transactions
#define MAX_ITEMS 100
#define MAX_TRANSACTIONS 1000

// Define the struct for an item
typedef struct {
  char name[50];
  int quantity;
  float price;
} Item;

// Define the struct for a transaction
typedef struct {
  char date[20];
  char description[100];
  float amount;
  int item_id;
} Transaction;

// Global variables to store the items and transactions
Item items[MAX_ITEMS];
Transaction transactions[MAX_TRANSACTIONS];

// Function to add an item to the list
void add_item(char *name, int quantity, float price) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, "") == 0) {
      strcpy(items[i].name, name);
      items[i].quantity = quantity;
      items[i].price = price;
      return;
    }
  }

  printf("Error: Item list is full.\n");
}

// Function to add a transaction to the list
void add_transaction(char *date, char *description, float amount, int item_id) {
  for (int i = 0; i < MAX_TRANSACTIONS; i++) {
    if (strcmp(transactions[i].date, "") == 0) {
      strcpy(transactions[i].date, date);
      strcpy(transactions[i].description, description);
      transactions[i].amount = amount;
      transactions[i].item_id = item_id;
      return;
    }
  }

  printf("Error: Transaction list is full.\n");
}

// Function to print the list of items
void print_items() {
  printf("Items:\n");
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (strcmp(items[i].name, "") != 0) {
      printf("  %s: %d (%f caps)\n", items[i].name, items[i].quantity, items[i].price);
    }
  }
}

// Function to print the list of transactions
void print_transactions() {
  printf("Transactions:\n");
  for (int i = 0; i < MAX_TRANSACTIONS; i++) {
    if (strcmp(transactions[i].date, "") != 0) {
      printf("  %s: %s (%f caps, item %d)\n", transactions[i].date, transactions[i].description, transactions[i].amount, transactions[i].item_id);
    }
  }
}

// Main function
int main() {
  // Add some items to the list
  add_item("Water", 10, 10);
  add_item("Food", 5, 20);
  add_item("Medicine", 2, 50);

  // Add some transactions to the list
  add_transaction("2023-01-01", "Purchased water", -10, 0);
  add_transaction("2023-01-02", "Purchased food", -20, 1);
  add_transaction("2023-01-03", "Purchased medicine", -50, 2);

  // Print the lists of items and transactions
  print_items();
  print_transactions();

  return 0;
}