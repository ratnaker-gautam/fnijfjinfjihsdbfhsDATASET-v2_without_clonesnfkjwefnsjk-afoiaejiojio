//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the structure of a transaction
typedef struct {
    char description[50];
    double amount;
    char type; // 'I' for income, 'E' for expense
} transaction_t;

// Function to add a transaction to the array
void add_transaction(transaction_t transactions[], int *num_transactions, char *description, double amount, char type) {
    // Check if the array is full
    if (*num_transactions == MAX_TRANSACTIONS) {
        printf("Error: The array of transactions is full.\n");
        return;
    }

    // Copy the description, amount, and type into the array
    strcpy(transactions[*num_transactions].description, description);
    transactions[*num_transactions].amount = amount;
    transactions[*num_transactions].type = type;

    // Increment the number of transactions
    (*num_transactions)++;
}

// Function to print the transactions
void print_transactions(transaction_t transactions[], int num_transactions) {
    // Print the header
    printf("%-5s %-50s %-10s %-10s\n", "ID", "Description", "Amount", "Type");

    // Print each transaction
    for (int i = 0; i < num_transactions; i++) {
        printf("%-5d %-50s %-10.2f %-10c\n", i + 1, transactions[i].description, transactions[i].amount, transactions[i].type);
    }
}

// Function to calculate the total income and expenses
void calculate_totals(transaction_t transactions[], int num_transactions, double *total_income, double *total_expenses) {
    // Initialize the totals to zero
    *total_income = 0;
    *total_expenses = 0;

    // Calculate the totals
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].type == 'I') {
            *total_income += transactions[i].amount;
        } else if (transactions[i].type == 'E') {
            *total_expenses += transactions[i].amount;
        }
    }
}

// Main function
int main() {
    // Define the array of transactions
    transaction_t transactions[MAX_TRANSACTIONS];

    // Initialize the number of transactions to zero
    int num_transactions = 0;

    // Add some transactions to the array
    add_transaction(transactions, &num_transactions, "Salary", 2000, 'I');
    add_transaction(transactions, &num_transactions, "Rent", -1000, 'E');
    add_transaction(transactions, &num_transactions, "Groceries", -200, 'E');
    add_transaction(transactions, &num_transactions, "Entertainment", -100, 'E');

    // Print the transactions
    print_transactions(transactions, num_transactions);

    // Calculate the total income and expenses
    double total_income, total_expenses;
    calculate_totals(transactions, num_transactions, &total_income, &total_expenses);

    // Print the totals
    printf("Total Income: $%.2f\n", total_income);
    printf("Total Expenses: $%.2f\n", total_expenses);

    return 0;
}