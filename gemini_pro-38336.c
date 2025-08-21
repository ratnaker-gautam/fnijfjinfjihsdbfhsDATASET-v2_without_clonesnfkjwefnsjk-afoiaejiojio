//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of categories and transactions
#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100

// Define the structure of a category
typedef struct {
  char name[50];
  double budget;
  double balance;
} Category;

// Define the structure of a transaction
typedef struct {
  char date[11];
  char description[50];
  double amount;
  char category[50];
} Transaction;

// Declare the global variables
Category categories[MAX_CATEGORIES];
Transaction transactions[MAX_TRANSACTIONS];
int num_categories = 0;
int num_transactions = 0;

// Function to add a category
void add_category(char *name, double budget) {
  if (num_categories == MAX_CATEGORIES) {
    printf("Error: Maximum number of categories reached.\n");
    return;
  }

  strcpy(categories[num_categories].name, name);
  categories[num_categories].budget = budget;
  categories[num_categories].balance = 0.0;
  num_categories++;
}

// Function to add a transaction
void add_transaction(char *date, char *description, double amount, char *category) {
  if (num_transactions == MAX_TRANSACTIONS) {
    printf("Error: Maximum number of transactions reached.\n");
    return;
  }

  strcpy(transactions[num_transactions].date, date);
  strcpy(transactions[num_transactions].description, description);
  transactions[num_transactions].amount = amount;
  strcpy(transactions[num_transactions].category, category);
  num_transactions++;
}

// Function to print the categories
void print_categories() {
  printf("Categories:\n");
  for (int i = 0; i < num_categories; i++) {
    printf("  %s: $%.2f / $%.2f\n", categories[i].name, categories[i].balance,
           categories[i].budget);
  }
}

// Function to print the transactions
void print_transactions() {
  printf("Transactions:\n");
  for (int i = 0; i < num_transactions; i++) {
    printf("  %s: %s - $%.2f (%s)\n", transactions[i].date, transactions[i].description,
           transactions[i].amount, transactions[i].category);
  }
}

// Function to get the total balance
double get_total_balance() {
  double total_balance = 0.0;
  for (int i = 0; i < num_categories; i++) {
    total_balance += categories[i].balance;
  }
  return total_balance;
}

// Function to get the total expenses
double get_total_expenses() {
  double total_expenses = 0.0;
  for (int i = 0; i < num_transactions; i++) {
    if (transactions[i].amount < 0.0) {
      total_expenses += transactions[i].amount;
    }
  }
  return total_expenses;
}

// Function to get the total income
double get_total_income() {
  double total_income = 0.0;
  for (int i = 0; i < num_transactions; i++) {
    if (transactions[i].amount > 0.0) {
      total_income += transactions[i].amount;
    }
  }
  return total_income;
}

// Function to main menu
void main_menu() {
  printf("Personal Finance Planner\n");
  printf("=======================\n");
  printf("1. Add a category\n");
  printf("2. Add a transaction\n");
  printf("3. Print categories\n");
  printf("4. Print transactions\n");
  printf("5. Get total balance\n");
  printf("6. Get total expenses\n");
  printf("7. Get total income\n");
  printf("8. Quit\n");
  printf("Enter your choice: ");
}

// Function to run the program
int main() {
  // Initialize the categories
  add_category("Food", 200.0);
  add_category("Entertainment", 100.0);
  add_category("Transportation", 150.0);

  // Initialize the transactions
  add_transaction("2023-01-01", "Groceries", -50.0, "Food");
  add_transaction("2023-01-05", "Movie tickets", -30.0, "Entertainment");
  add_transaction("2023-01-10", "Gas", -20.0, "Transportation");
  add_transaction("2023-01-15", "Paycheck", 1000.0, "Income");

  // Run the main loop
  int choice = 0;
  while (choice != 8) {
    main_menu();
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        char name[50];
        double budget;
        printf("Enter category name: ");
        scanf("%s", name);
        printf("Enter budget: ");
        scanf("%lf", &budget);
        add_category(name, budget);
        break;
      case 2:
        char date[11];
        char description[50];
        double amount;
        char category[50];
        printf("Enter date (YYYY-MM-DD): ");
        scanf("%s", date);
        printf("Enter description: ");
        scanf("%s", description);
        printf("Enter amount: ");
        scanf("%lf", &amount);
        printf("Enter category: ");
        scanf("%s", category);
        add_transaction(date, description, amount, category);
        break;
      case 3:
        print_categories();
        break;
      case 4:
        print_transactions();
        break;
      case 5:
        printf("Total balance: $%.2f\n", get_total_balance());
        break;
      case 6:
        printf("Total expenses: $%.2f\n", get_total_expenses());
        break;
      case 7:
        printf("Total income: $%.2f\n", get_total_income());
        break;
      case 8:
        printf("Goodbye!\n");
        break;
      default:
        printf("Invalid choice.\n");
        break;
    }
  }

  return 0;
}