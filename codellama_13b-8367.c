//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: authentic
/*
 * A unique C Medical Store Management System example program in an authentic style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 100
#define MAX_NAME_LENGTH 20

// Define a structure to represent a customer
struct Customer {
  char name[MAX_NAME_LENGTH];
  int age;
  float balance;
};

// Define a structure to represent an item
struct Item {
  char name[MAX_NAME_LENGTH];
  float price;
  int quantity;
};

// Define a structure to represent a transaction
struct Transaction {
  int customer_id;
  int item_id;
  float amount;
  time_t timestamp;
};

// Define an array to hold the customers
struct Customer customers[MAX_CUSTOMERS];

// Define an array to hold the items
struct Item items[MAX_ITEMS];

// Define an array to hold the transactions
struct Transaction transactions[MAX_ITEMS * MAX_CUSTOMERS];

// Function to add a new customer
int addCustomer(char* name, int age, float balance) {
  // Find an empty slot in the customers array
  int i;
  for (i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].name[0] == '\0') {
      break;
    }
  }

  // Add the new customer to the array
  strcpy(customers[i].name, name);
  customers[i].age = age;
  customers[i].balance = balance;

  // Return the index of the new customer
  return i;
}

// Function to add a new item
int addItem(char* name, float price, int quantity) {
  // Find an empty slot in the items array
  int i;
  for (i = 0; i < MAX_ITEMS; i++) {
    if (items[i].name[0] == '\0') {
      break;
    }
  }

  // Add the new item to the array
  strcpy(items[i].name, name);
  items[i].price = price;
  items[i].quantity = quantity;

  // Return the index of the new item
  return i;
}

// Function to add a new transaction
void addTransaction(int customer_id, int item_id, float amount) {
  // Find an empty slot in the transactions array
  int i;
  for (i = 0; i < MAX_ITEMS * MAX_CUSTOMERS; i++) {
    if (transactions[i].customer_id == 0) {
      break;
    }
  }

  // Add the new transaction to the array
  transactions[i].customer_id = customer_id;
  transactions[i].item_id = item_id;
  transactions[i].amount = amount;
  transactions[i].timestamp = time(NULL);
}

// Function to process a transaction
void processTransaction(int customer_id, int item_id) {
  // Find the customer and item
  struct Customer* customer = &customers[customer_id];
  struct Item* item = &items[item_id];

  // Check if the customer has enough balance
  if (customer->balance < item->price) {
    printf("Insufficient balance.\n");
    return;
  }

  // Update the customer balance
  customer->balance -= item->price;

  // Update the item quantity
  item->quantity--;

  // Add the transaction
  addTransaction(customer_id, item_id, item->price);

  // Print the transaction details
  printf("Transaction processed.\n");
}

int main() {
  // Add some customers
  addCustomer("John", 25, 100.00);
  addCustomer("Jane", 30, 50.00);

  // Add some items
  addItem("Pen", 5.00, 10);
  addItem("Paper", 10.00, 5);
  addItem("Notebook", 20.00, 3);

  // Process some transactions
  processTransaction(0, 0);
  processTransaction(0, 1);
  processTransaction(1, 2);

  // Print the customer balances
  printf("Customer balances:\n");
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    printf("%s: $%.2f\n", customers[i].name, customers[i].balance);
  }

  // Print the item quantities
  printf("Item quantities:\n");
  for (int i = 0; i < MAX_ITEMS; i++) {
    printf("%s: %d\n", items[i].name, items[i].quantity);
  }

  // Print the transactions
  printf("Transactions:\n");
  for (int i = 0; i < MAX_ITEMS * MAX_CUSTOMERS; i++) {
    printf("Customer %s purchased %s for $%.2f on %s", customers[transactions[i].customer_id].name, items[transactions[i].item_id].name, transactions[i].amount, ctime(&transactions[i].timestamp));
  }

  return 0;
}