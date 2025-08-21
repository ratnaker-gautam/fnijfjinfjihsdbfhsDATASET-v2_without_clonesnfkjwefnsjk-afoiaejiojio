//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 10

// Transaction struct
typedef struct {
    char description[50];
    double amount;
    char category[20];
} Transaction;

// Category struct
typedef struct {
    char name[20];
    double total;
} Category;

// Function to add a transaction
void add_transaction(Transaction *transactions, int *num_transactions, char *description, double amount, char *category) {
    // Check if the array is full
    if (*num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Transaction array is full.\n");
        return;
    }

    // Add the transaction to the array
    strcpy(transactions[*num_transactions].description, description);
    transactions[*num_transactions].amount = amount;
    strcpy(transactions[*num_transactions].category, category);

    // Increment the number of transactions
    (*num_transactions)++;
}

// Function to add a category
void add_category(Category *categories, int *num_categories, char *name) {
    // Check if the array is full
    if (*num_categories >= MAX_CATEGORIES) {
        printf("Error: Category array is full.\n");
        return;
    }

    // Add the category to the array
    strcpy(categories[*num_categories].name, name);
    categories[*num_categories].total = 0;

    // Increment the number of categories
    (*num_categories)++;
}

// Function to update a category total
void update_category_total(Category *categories, int num_categories, char *category, double amount) {
    // Find the category
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            // Update the category total
            categories[i].total += amount;
            return;
        }
    }

    // If the category was not found, add it
    add_category(categories, &num_categories, category);
    update_category_total(categories, num_categories, category, amount);
}

// Function to print the transactions
void print_transactions(Transaction *transactions, int num_transactions) {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s %f %s\n", transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

// Function to print the categories
void print_categories(Category *categories, int num_categories) {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s %f\n", categories[i].name, categories[i].total);
    }
}

// Main function
int main() {
    // Create the arrays to store the transactions and categories
    Transaction transactions[MAX_TRANSACTIONS];
    Category categories[MAX_CATEGORIES];

    // Initialize the number of transactions and categories
    int num_transactions = 0;
    int num_categories = 0;

    // Add some sample transactions
    add_transaction(transactions, &num_transactions, "Groceries", 50.00, "Food");
    add_transaction(transactions, &num_transactions, "Gas", 20.00, "Transportation");
    add_transaction(transactions, &num_transactions, "Entertainment", 30.00, "Entertainment");
    add_transaction(transactions, &num_transactions, "Rent", 1000.00, "Housing");

    // Add some sample categories
    add_category(categories, &num_categories, "Food");
    add_category(categories, &num_categories, "Transportation");
    add_category(categories, &num_categories, "Entertainment");
    add_category(categories, &num_categories, "Housing");

    // Update the category totals
    for (int i = 0; i < num_transactions; i++) {
        update_category_total(categories, num_categories, transactions[i].category, transactions[i].amount);
    }

    // Print the transactions and categories
    print_transactions(transactions, num_transactions);
    print_categories(categories, num_categories);

    return 0;
}