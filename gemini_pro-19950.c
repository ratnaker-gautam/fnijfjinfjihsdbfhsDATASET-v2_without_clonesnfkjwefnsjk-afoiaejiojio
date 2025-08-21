//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the MAX length of each category name
#define CAT_NAME_MAX_LEN 50

// Define the MAX number of categories
#define MAX_CATS 10

// Define the MAX length of each transaction description
#define TRANS_DESC_MAX_LEN 100

// Define the MAX number of transactions
#define MAX_TRANS 100

// Declare the struct for a category
typedef struct {
  char name[CAT_NAME_MAX_LEN];
  float balance;
} Category;

// Declare the struct for a transaction
typedef struct {
  char description[TRANS_DESC_MAX_LEN];
  float amount;
  char category[CAT_NAME_MAX_LEN];
} Transaction;

// Declare the array of categories
Category categories[MAX_CATS];

// Declare the array of transactions
Transaction transactions[MAX_TRANS];

// Declare the number of categories
int num_cats;

// Declare the number of transactions
int num_trans;

// Function to add a category
void add_category(char *name) {
  // Check if the array of categories is full
  if (num_cats >= MAX_CATS) {
    printf("Error: The array of categories is full.\n");
    return;
  }

  // Copy the name of the category into the array
  strcpy(categories[num_cats].name, name);

  // Set the balance of the category to 0
  categories[num_cats].balance = 0;

  // Increment the number of categories
  num_cats++;
}

// Function to add a transaction
void add_transaction(char *description, float amount, char *category) {
  // Check if the array of transactions is full
  if (num_trans >= MAX_TRANS) {
    printf("Error: The array of transactions is full.\n");
    return;
  }

  // Copy the description of the transaction into the array
  strcpy(transactions[num_trans].description, description);

  // Set the amount of the transaction
  transactions[num_trans].amount = amount;

  // Copy the category of the transaction into the array
  strcpy(transactions[num_trans].category, category);

  // Increment the number of transactions
  num_trans++;
}

// Function to print the categories
void print_categories() {
  // Print the header
  printf("%-50s%-20s\n", "Category", "Balance");

  // Print each category
  for (int i = 0; i < num_cats; i++) {
    printf("%-50s%-20.2f\n", categories[i].name, categories[i].balance);
  }
}

// Function to print the transactions
void print_transactions() {
  // Print the header
  printf("%-100s%-20s%-20s\n", "Description", "Amount", "Category");

  // Print each transaction
  for (int i = 0; i < num_trans; i++) {
    printf("%-100s%-20.2f%-20s\n", transactions[i].description, transactions[i].amount, transactions[i].category);
  }
}

// Function to get the total balance
float get_total_balance() {
  // Calculate the total balance
  float total_balance = 0;
  for (int i = 0; i < num_cats; i++) {
    total_balance += categories[i].balance;
  }

  // Return the total balance
  return total_balance;
}

// Function to main
int main() {
  // Add some categories
  add_category("Food");
  add_category("Entertainment");
  add_category("Housing");
  add_category("Transportation");
  add_category("Savings");

  // Add some transactions
  add_transaction("Groceries", -50.00, "Food");
  add_transaction("Movie tickets", -20.00, "Entertainment");
  add_transaction("Rent", -1000.00, "Housing");
  add_transaction("Gas", -50.00, "Transportation");
  add_transaction("Savings deposit", 100.00, "Savings");

  // Print the categories
  printf("Categories:\n");
  print_categories();

  // Print the transactions
  printf("Transactions:\n");
  print_transactions();

  // Get the total balance
  float total_balance = get_total_balance();

  // Print the total balance
  printf("Total balance: %.2f\n", total_balance);

  return 0;
}