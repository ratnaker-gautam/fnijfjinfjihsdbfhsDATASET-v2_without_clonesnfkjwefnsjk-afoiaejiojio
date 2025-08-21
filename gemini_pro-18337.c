//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the maximum length of a transaction description
#define MAX_DESCRIPTION_LENGTH 50

// Define the transaction types
typedef enum {
    INCOME,
    EXPENSE
} transaction_type;

// Define the transaction struct
typedef struct {
    transaction_type type;
    char description[MAX_DESCRIPTION_LENGTH];
    float amount;
} transaction;

// Function to create a new transaction
transaction* create_transaction(transaction_type type, char* description, float amount) {
    transaction* new_transaction = malloc(sizeof(transaction));
    if (new_transaction == NULL) {
        perror("Error allocating memory for new transaction");
        exit(1);
    }

    new_transaction->type = type;
    strcpy(new_transaction->description, description);
    new_transaction->amount = amount;

    return new_transaction;
}

// Function to add a transaction to the list of transactions
void add_transaction(transaction** transactions, int* num_transactions, transaction* new_transaction) {
    if (*num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached\n");
        return;
    }

    transactions[*num_transactions] = new_transaction;
    (*num_transactions)++;
}

// Function to print the list of transactions
void print_transactions(transaction** transactions, int num_transactions) {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        transaction* transaction = transactions[i];
        printf("%s: %s - $%.2f\n", transaction->type == INCOME ? "Income" : "Expense", transaction->description, transaction->amount);
    }
}

// Function to calculate the total income
float calculate_total_income(transaction** transactions, int num_transactions) {
    float total_income = 0;
    for (int i = 0; i < num_transactions; i++) {
        transaction* transaction = transactions[i];
        if (transaction->type == INCOME) {
            total_income += transaction->amount;
        }
    }

    return total_income;
}

// Function to calculate the total expenses
float calculate_total_expenses(transaction** transactions, int num_transactions) {
    float total_expenses = 0;
    for (int i = 0; i < num_transactions; i++) {
        transaction* transaction = transactions[i];
        if (transaction->type == EXPENSE) {
            total_expenses += transaction->amount;
        }
    }

    return total_expenses;
}

// Function to calculate the net income
float calculate_net_income(transaction** transactions, int num_transactions) {
    float total_income = calculate_total_income(transactions, num_transactions);
    float total_expenses = calculate_total_expenses(transactions, num_transactions);

    return total_income - total_expenses;
}

// Function to free the memory allocated for the transactions
void free_transactions(transaction** transactions, int num_transactions) {
    for (int i = 0; i < num_transactions; i++) {
        free(transactions[i]);
    }
}

// Main function
int main() {
    // Create an array of transactions
    transaction* transactions[MAX_TRANSACTIONS];

    // Initialize the number of transactions to 0
    int num_transactions = 0;

    // Add some sample transactions
    add_transaction(transactions, &num_transactions, create_transaction(INCOME, "Salary", 2000));
    add_transaction(transactions, &num_transactions, create_transaction(EXPENSE, "Rent", 1000));
    add_transaction(transactions, &num_transactions, create_transaction(INCOME, "Investments", 500));
    add_transaction(transactions, &num_transactions, create_transaction(EXPENSE, "Groceries", 200));
    add_transaction(transactions, &num_transactions, create_transaction(EXPENSE, "Entertainment", 100));

    // Print the list of transactions
    print_transactions(transactions, num_transactions);

    // Calculate the total income
    float total_income = calculate_total_income(transactions, num_transactions);

    // Calculate the total expenses
    float total_expenses = calculate_total_expenses(transactions, num_transactions);

    // Calculate the net income
    float net_income = calculate_net_income(transactions, num_transactions);

    // Print the financial summary
    printf("\nFinancial Summary:\n");
    printf("Total Income: $%.2f\n", total_income);
    printf("Total Expenses: $%.2f\n", total_expenses);
    printf("Net Income: $%.2f\n", net_income);

    // Free the memory allocated for the transactions
    free_transactions(transactions, num_transactions);

    return 0;
}