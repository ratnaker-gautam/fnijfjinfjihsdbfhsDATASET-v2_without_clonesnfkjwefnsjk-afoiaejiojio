//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double budget;
    double balance;
} category_t;

typedef struct {
    char date[11];
    char description[50];
    double amount;
    char category[50];
} transaction_t;

// Function to add a new category
void add_category(category_t *categories, int *num_categories, char *name, double budget) {
    if (*num_categories < MAX_CATEGORIES) {
        strcpy(categories[*num_categories].name, name);
        categories[*num_categories].budget = budget;
        categories[*num_categories].balance = 0.0;
        (*num_categories)++;
    } else {
        printf("Error: Maximum number of categories reached.\n");
    }
}

// Function to add a new transaction
void add_transaction(transaction_t *transactions, int *num_transactions, char *date, char *description, double amount, char *category) {
    if (*num_transactions < MAX_TRANSACTIONS) {
        strcpy(transactions[*num_transactions].date, date);
        strcpy(transactions[*num_transactions].description, description);
        transactions[*num_transactions].amount = amount;
        strcpy(transactions[*num_transactions].category, category);
        (*num_transactions)++;
    } else {
        printf("Error: Maximum number of transactions reached.\n");
    }
}

// Function to print the list of categories
void print_categories(category_t *categories, int num_categories) {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("  %s: %.2f (Budget: %.2f)\n", categories[i].name, categories[i].balance, categories[i].budget);
    }
}

// Function to print the list of transactions
void print_transactions(transaction_t *transactions, int num_transactions) {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("  %s: %s %.2f (%s)\n", transactions[i].date, transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

// Function to get the total expenses for a given category
double get_category_expenses(transaction_t *transactions, int num_transactions, char *category) {
    double total = 0.0;
    for (int i = 0; i < num_transactions; i++) {
        if (strcmp(transactions[i].category, category) == 0) {
            total += transactions[i].amount;
        }
    }
    return total;
}

// Function to get the total expenses for all categories
double get_total_expenses(transaction_t *transactions, int num_transactions) {
    double total = 0.0;
    for (int i = 0; i < num_transactions; i++) {
        total += transactions[i].amount;
    }
    return total;
}

// Function to get the remaining budget for a given category
double get_remaining_budget(category_t *categories, int num_categories, char *category) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            return categories[i].budget - categories[i].balance;
        }
    }
    return 0.0;
}

// Function to get the total remaining budget for all categories
double get_total_remaining_budget(category_t *categories, int num_categories) {
    double total = 0.0;
    for (int i = 0; i < num_categories; i++) {
        total += categories[i].budget - categories[i].balance;
    }
    return total;
}

// Main function
int main() {
    // Create an array of categories
    category_t categories[MAX_CATEGORIES];
    int num_categories = 0;

    // Add some categories
    add_category(categories, &num_categories, "Food", 200.0);
    add_category(categories, &num_categories, "Entertainment", 100.0);
    add_category(categories, &num_categories, "Transportation", 150.0);

    // Create an array of transactions
    transaction_t transactions[MAX_TRANSACTIONS];
    int num_transactions = 0;

    // Add some transactions
    add_transaction(transactions, &num_transactions, "2023-01-01", "Groceries", 50.0, "Food");
    add_transaction(transactions, &num_transactions, "2023-01-05", "Movie tickets", 20.0, "Entertainment");
    add_transaction(transactions, &num_transactions, "2023-01-10", "Gas", 30.0, "Transportation");

    // Print the list of categories
    print_categories(categories, num_categories);

    // Print the list of transactions
    print_transactions(transactions, num_transactions);

    // Get the total expenses for a given category
    double food_expenses = get_category_expenses(transactions, num_transactions, "Food");
    printf("Total food expenses: %.2f\n", food_expenses);

    // Get the total expenses for all categories
    double total_expenses = get_total_expenses(transactions, num_transactions);
    printf("Total expenses: %.2f\n", total_expenses);

    // Get the remaining budget for a given category
    double remaining_food_budget = get_remaining_budget(categories, num_categories, "Food");
    printf("Remaining food budget: %.2f\n", remaining_food_budget);

    // Get the total remaining budget for all categories
    double total_remaining_budget = get_total_remaining_budget(categories, num_categories);
    printf("Total remaining budget: %.2f\n", total_remaining_budget);

    return 0;
}