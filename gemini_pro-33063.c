//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the different transaction types
#define INCOME 1
#define EXPENSE 2

// Define the structure of a transaction
typedef struct {
    int type;
    double amount;
    char description[50];
} transaction;

// Function to add a transaction
void add_transaction(transaction *transactions, int *num_transactions, int type, double amount, char *description) {
    // Check if the number of transactions is less than the maximum
    if (*num_transactions < MAX_TRANSACTIONS) {
        // Add the transaction to the array
        transactions[*num_transactions].type = type;
        transactions[*num_transactions].amount = amount;
        strcpy(transactions[*num_transactions].description, description);
        
        // Increment the number of transactions
        (*num_transactions)++;
    } else {
        printf("Error: Maximum number of transactions reached.\n");
    }
}

// Function to print the transactions
void print_transactions(transaction *transactions, int num_transactions) {
    // Print the header
    printf("%-10s %-10s %-50s\n", "Type", "Amount", "Description");

    // Print the transactions
    for (int i = 0; i < num_transactions; i++) {
        // Get the transaction type
        char *type;
        if (transactions[i].type == INCOME) {
            type = "Income";
        } else if (transactions[i].type == EXPENSE) {
            type = "Expense";
        } else {
            type = "Unknown";
        }

        // Print the transaction
        printf("%-10s %-10.2f %-50s\n", type, transactions[i].amount, transactions[i].description);
    }
}

// Function to calculate the total income
double calculate_total_income(transaction *transactions, int num_transactions) {
    double total_income = 0;

    // Loop through the transactions and add the income amounts
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].type == INCOME) {
            total_income += transactions[i].amount;
        }
    }

    return total_income;
}

// Function to calculate the total expenses
double calculate_total_expenses(transaction *transactions, int num_transactions) {
    double total_expenses = 0;

    // Loop through the transactions and add the expense amounts
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].type == EXPENSE) {
            total_expenses += transactions[i].amount;
        }
    }

    return total_expenses;
}

// Function to calculate the net income
double calculate_net_income(transaction *transactions, int num_transactions) {
    double total_income = calculate_total_income(transactions, num_transactions);
    double total_expenses = calculate_total_expenses(transactions, num_transactions);

    return total_income - total_expenses;
}

// Function to print the financial summary
void print_financial_summary(transaction *transactions, int num_transactions) {
    double total_income = calculate_total_income(transactions, num_transactions);
    double total_expenses = calculate_total_expenses(transactions, num_transactions);
    double net_income = calculate_net_income(transactions, num_transactions);

    // Print the summary
    printf("\nFinancial Summary:\n");
    printf("Total Income: $%.2f\n", total_income);
    printf("Total Expenses: $%.2f\n", total_expenses);
    printf("Net Income: $%.2f\n", net_income);
}

// Main function
int main() {
    // Create an array of transactions
    transaction transactions[MAX_TRANSACTIONS];

    // Initialize the number of transactions to 0
    int num_transactions = 0;

    // Add some sample transactions
    add_transaction(transactions, &num_transactions, INCOME, 1000, "Salary");
    add_transaction(transactions, &num_transactions, EXPENSE, 200, "Rent");
    add_transaction(transactions, &num_transactions, EXPENSE, 100, "Groceries");
    add_transaction(transactions, &num_transactions, INCOME, 500, "Bonus");
    add_transaction(transactions, &num_transactions, EXPENSE, 50, "Entertainment");

    // Print the transactions
    printf("Transactions:\n");
    print_transactions(transactions, num_transactions);

    // Print the financial summary
    print_financial_summary(transactions, num_transactions);

    return 0;
}