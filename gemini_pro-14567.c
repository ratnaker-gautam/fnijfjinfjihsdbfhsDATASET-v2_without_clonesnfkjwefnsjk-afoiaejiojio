//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the transaction structure
typedef struct {
    char description[50];
    float amount;
    char type; // 'I' for income, 'E' for expense
} Transaction;

// Function to add a transaction
void addTransaction(Transaction *transactions, int *numTransactions, char *description, float amount, char type) {
    // Check if the maximum number of transactions has been reached
    if (*numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    // Add the transaction to the array
    strcpy(transactions[*numTransactions].description, description);
    transactions[*numTransactions].amount = amount;
    transactions[*numTransactions].type = type;

    // Increment the number of transactions
    (*numTransactions)++;
}

// Function to print the transactions
void printTransactions(Transaction *transactions, int numTransactions) {
    // Print the header
    printf("Transactions:\n");
    printf("Description\t\tAmount\tType\n");

    // Print each transaction
    for (int i = 0; i < numTransactions; i++) {
        printf("%s\t\t%.2f\t%c\n", transactions[i].description, transactions[i].amount, transactions[i].type);
    }
}

// Function to calculate the total income
float calculateTotalIncome(Transaction *transactions, int numTransactions) {
    float totalIncome = 0;

    // Add the amount of each income transaction to the total
    for (int i = 0; i < numTransactions; i++) {
        if (transactions[i].type == 'I') {
            totalIncome += transactions[i].amount;
        }
    }

    return totalIncome;
}

// Function to calculate the total expenses
float calculateTotalExpenses(Transaction *transactions, int numTransactions) {
    float totalExpenses = 0;

    // Add the amount of each expense transaction to the total
    for (int i = 0; i < numTransactions; i++) {
        if (transactions[i].type == 'E') {
            totalExpenses += transactions[i].amount;
        }
    }

    return totalExpenses;
}

// Function to calculate the net income
float calculateNetIncome(Transaction *transactions, int numTransactions) {
    float totalIncome = calculateTotalIncome(transactions, numTransactions);
    float totalExpenses = calculateTotalExpenses(transactions, numTransactions);

    // Calculate the net income
    float netIncome = totalIncome - totalExpenses;

    return netIncome;
}

// Function to print the financial summary
void printFinancialSummary(Transaction *transactions, int numTransactions) {
    // Calculate the total income, total expenses, and net income
    float totalIncome = calculateTotalIncome(transactions, numTransactions);
    float totalExpenses = calculateTotalExpenses(transactions, numTransactions);
    float netIncome = calculateNetIncome(transactions, numTransactions);

    // Print the financial summary
    printf("Financial Summary:\n");
    printf("Total Income: %.2f\n", totalIncome);
    printf("Total Expenses: %.2f\n", totalExpenses);
    printf("Net Income: %.2f\n", netIncome);
}

// Main function
int main() {
    // Create an array of transactions
    Transaction transactions[MAX_TRANSACTIONS];

    // Initialize the number of transactions to 0
    int numTransactions = 0;

    // Add some sample transactions
    addTransaction(transactions, &numTransactions, "Salary", 2000.00, 'I');
    addTransaction(transactions, &numTransactions, "Rent", -1000.00, 'E');
    addTransaction(transactions, &numTransactions, "Groceries", -200.00, 'E');
    addTransaction(transactions, &numTransactions, "Entertainment", -100.00, 'E');

    // Print the transactions
    printTransactions(transactions, numTransactions);

    // Print the financial summary
    printFinancialSummary(transactions, numTransactions);

    return 0;
}