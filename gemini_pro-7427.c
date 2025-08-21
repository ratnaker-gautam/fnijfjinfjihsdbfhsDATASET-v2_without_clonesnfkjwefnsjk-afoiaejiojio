//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions and categories
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 10

// Define the transaction structure
typedef struct {
    char description[50];
    float amount;
    int category;
} Transaction;

// Define the category structure
typedef struct {
    char name[20];
    float budget;
    float balance;
} Category;

// Declare the global variables
Transaction transactions[MAX_TRANSACTIONS];
Category categories[MAX_CATEGORIES];
int num_transactions = 0;
int num_categories = 0;

// Function to add a transaction
void add_transaction(char *description, float amount, int category) {
    if (num_transactions == MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].category = category;

    num_transactions++;
}

// Function to add a category
void add_category(char *name, float budget) {
    if (num_categories == MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].budget = budget;
    categories[num_categories].balance = 0;

    num_categories++;
}

// Function to print the transactions
void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("%s\t%.2f\t%s\n", transactions[i].description, transactions[i].amount, categories[transactions[i].category].name);
    }
}

// Function to print the categories
void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("%s\t%.2f\t%.2f\n", categories[i].name, categories[i].budget, categories[i].balance);
    }
}

// Function to update the category balances
void update_balances() {
    for (int i = 0; i < num_categories; i++) {
        categories[i].balance = 0;
    }

    for (int i = 0; i < num_transactions; i++) {
        categories[transactions[i].category].balance += transactions[i].amount;
    }
}

// Function to print the report
void print_report() {
    printf("Transactions:\n");
    print_transactions();

    printf("\nCategories:\n");
    print_categories();

    printf("\nSummary:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\t%.2f\t%.2f\n", categories[i].name, categories[i].budget, categories[i].balance);
    }
}

// Main function
int main() {
    // Add some initial categories
    add_category("Groceries", 200);
    add_category("Entertainment", 100);
    add_category("Transportation", 300);

    // Add some initial transactions
    add_transaction("Groceries", -50, 0);
    add_transaction("Entertainment", -20, 1);
    add_transaction("Transportation", -100, 2);

    // Update the category balances
    update_balances();

    // Print the report
    print_report();

    return 0;
}