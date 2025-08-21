//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the structure of a transaction
typedef struct {
    char description[50];
    double amount;
    int type; // 0 for expense, 1 for income
} transaction_t;

// Function to add a transaction
void add_transaction(transaction_t* transactions, int* num_transactions, char* description, double amount, int type) {
    // Check if the number of transactions has reached the maximum
    if (*num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    // Add the transaction to the array
    strcpy(transactions[*num_transactions].description, description);
    transactions[*num_transactions].amount = amount;
    transactions[*num_transactions].type = type;

    // Increment the number of transactions
    (*num_transactions)++;
}

// Function to print the transactions
void print_transactions(transaction_t* transactions, int num_transactions) {
    // Loop through the transactions and print them
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%.2f\n", transactions[i].description, transactions[i].amount);
    }
}

// Function to calculate the total expenses
double calculate_total_expenses(transaction_t* transactions, int num_transactions) {
    // Initialize the total expenses to 0
    double total_expenses = 0;

    // Loop through the transactions and add the expenses to the total
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].type == 0) {
            total_expenses += transactions[i].amount;
        }
    }

    // Return the total expenses
    return total_expenses;
}

// Function to calculate the total income
double calculate_total_income(transaction_t* transactions, int num_transactions) {
    // Initialize the total income to 0
    double total_income = 0;

    // Loop through the transactions and add the income to the total
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].type == 1) {
            total_income += transactions[i].amount;
        }
    }

    // Return the total income
    return total_income;
}

// Function to calculate the net worth
double calculate_net_worth(transaction_t* transactions, int num_transactions) {
    // Calculate the total expenses and total income
    double total_expenses = calculate_total_expenses(transactions, num_transactions);
    double total_income = calculate_total_income(transactions, num_transactions);

    // Calculate the net worth
    double net_worth = total_income - total_expenses;

    // Return the net worth
    return net_worth;
}

int main() {
    // Create an array of transactions
    transaction_t transactions[MAX_TRANSACTIONS];

    // Initialize the number of transactions to 0
    int num_transactions = 0;

    // Add some transactions to the array
    add_transaction(transactions, &num_transactions, "Salary", 2000, 1);
    add_transaction(transactions, &num_transactions, "Rent", -500, 0);
    add_transaction(transactions, &num_transactions, "Groceries", -100, 0);
    add_transaction(transactions, &num_transactions, "Savings", 500, 1);

    // Print the transactions
    printf("Transactions:\n");
    print_transactions(transactions, num_transactions);

    // Calculate the total expenses
    double total_expenses = calculate_total_expenses(transactions, num_transactions);

    // Calculate the total income
    double total_income = calculate_total_income(transactions, num_transactions);

    // Calculate the net worth
    double net_worth = calculate_net_worth(transactions, num_transactions);

    // Print the total expenses, total income, and net worth
    printf("\nTotal expenses: $%.2f\n", total_expenses);
    printf("Total income: $%.2f\n", total_income);
    printf("Net worth: $%.2f\n", net_worth);

    return 0;
}