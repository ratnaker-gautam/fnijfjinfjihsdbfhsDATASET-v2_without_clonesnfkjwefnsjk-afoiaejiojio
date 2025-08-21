//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the transaction structure
typedef struct {
    char description[50];
    float amount;
    int type;  // 0 for income, 1 for expense
} Transaction;

// Function to add a transaction
void add_transaction(Transaction *transactions, int *num_transactions, char *description, float amount, int type) {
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
void print_transactions(Transaction *transactions, int num_transactions) {
    // Print the header
    printf("%-5s %-20s %-10s %-10s\n", "No.", "Description", "Amount", "Type");

    // Print each transaction
    for (int i = 0; i < num_transactions; i++) {
        printf("%-5d %-20s %-10.2f %-10s\n", i + 1, transactions[i].description, transactions[i].amount, transactions[i].type == 0 ? "Income" : "Expense");
    }
}

// Function to calculate the total income and expenses
void calculate_totals(Transaction *transactions, int num_transactions, float *total_income, float *total_expenses) {
    // Initialize the totals
    *total_income = 0;
    *total_expenses = 0;

    // Calculate the totals
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].type == 0) {
            *total_income += transactions[i].amount;
        } else {
            *total_expenses += transactions[i].amount;
        }
    }
}

// Function to print the totals
void print_totals(float total_income, float total_expenses) {
    // Print the totals
    printf("\n%-15s %-10.2f\n", "Total Income:", total_income);
    printf("%-15s %-10.2f\n", "Total Expenses:", total_expenses);
    printf("%-15s %-10.2f\n", "Net Income:", total_income - total_expenses);
}

// Main function
int main() {
    // Declare the array of transactions
    Transaction transactions[MAX_TRANSACTIONS];

    // Initialize the number of transactions
    int num_transactions = 0;

    // Add some sample transactions
    add_transaction(transactions, &num_transactions, "Salary", 2000, 0);
    add_transaction(transactions, &num_transactions, "Rent", -500, 1);
    add_transaction(transactions, &num_transactions, "Groceries", -100, 1);
    add_transaction(transactions, &num_transactions, "Savings", 200, 0);
    add_transaction(transactions, &num_transactions, "Entertainment", -50, 1);
    add_transaction(transactions, &num_transactions, "Investment", 1000, 0);

    // Print the transactions
    print_transactions(transactions, num_transactions);

    // Calculate the totals
    float total_income, total_expenses;
    calculate_totals(transactions, num_transactions, &total_income, &total_expenses);

    // Print the totals
    print_totals(total_income, total_expenses);

    return 0;
}