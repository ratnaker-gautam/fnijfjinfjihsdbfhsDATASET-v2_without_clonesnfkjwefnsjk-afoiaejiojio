//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Sherlock's Personal Finance Planner

// Constants
#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100

// Typedefs
typedef struct {
    char name[50];
    double balance;
} Category;

typedef struct {
    char date[11];
    char description[50];
    double amount;
    char category[50];
} Transaction;

// Global variables
Category categories[MAX_CATEGORIES];
Transaction transactions[MAX_TRANSACTIONS];
int num_categories = 0;
int num_transactions = 0;

// Function prototypes
void add_category(char *name, double balance);
void add_transaction(char *date, char *description, double amount, char *category);
void print_categories();
void print_transactions();
void print_report();

// Main function
int main() {
    // Add some sample categories
    add_category("Income", 1000.00);
    add_category("Expenses", -500.00);
    add_category("Savings", 500.00);

    // Add some sample transactions
    add_transaction("2023-01-01", "Salary", 1000.00, "Income");
    add_transaction("2023-01-05", "Rent", -500.00, "Expenses");
    add_transaction("2023-01-10", "Groceries", -100.00, "Expenses");
    add_transaction("2023-01-15", "Savings deposit", 500.00, "Savings");

    // Print the categories
    printf("Categories:\n");
    print_categories();

    // Print the transactions
    printf("\nTransactions:\n");
    print_transactions();

    // Print the report
    printf("\nReport:\n");
    print_report();

    return 0;
}

// Function definitions

void add_category(char *name, double balance) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].balance = balance;
    num_categories++;
}

void add_transaction(char *date, char *description, double amount, char *category) {
    strcpy(transactions[num_transactions].date, date);
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].category, category);
    num_transactions++;
}

void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("  %s: $%.2f\n", categories[i].name, categories[i].balance);
    }
}

void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("  %s: %s - $%.2f (%s)\n", transactions[i].date, transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

void print_report() {
    // Calculate the total income
    double total_income = 0.00;
    for (int i = 0; i < num_transactions; i++) {
        if (strcmp(transactions[i].category, "Income") == 0) {
            total_income += transactions[i].amount;
        }
    }

    // Calculate the total expenses
    double total_expenses = 0.00;
    for (int i = 0; i < num_transactions; i++) {
        if (strcmp(transactions[i].category, "Expenses") == 0) {
            total_expenses += transactions[i].amount;
        }
    }

    // Calculate the total savings
    double total_savings = 0.00;
    for (int i = 0; i < num_transactions; i++) {
        if (strcmp(transactions[i].category, "Savings") == 0) {
            total_savings += transactions[i].amount;
        }
    }

    // Print the report
    printf("  Total Income: $%.2f\n", total_income);
    printf("  Total Expenses: $%.2f\n", total_expenses);
    printf("  Total Savings: $%.2f\n", total_savings);
}