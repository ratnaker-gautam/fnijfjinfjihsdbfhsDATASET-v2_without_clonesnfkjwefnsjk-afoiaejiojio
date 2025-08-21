//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of accounts and transactions
#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

// Define the structure for an account
typedef struct {
    char name[50];
    double balance;
} Account;

// Define the structure for a transaction
typedef struct {
    char description[100];
    double amount;
    int account_index;
} Transaction;

// Define the main data structure
typedef struct {
    Account accounts[MAX_ACCOUNTS];
    Transaction transactions[MAX_TRANSACTIONS];
    int num_accounts;
    int num_transactions;
} FinancePlanner;

// Function to initialize the planner
void initPlanner(FinancePlanner* planner) {
    planner->num_accounts = 0;
    planner->num_transactions = 0;
}

// Function to add an account
void addAccount(FinancePlanner* planner, const char* name, double balance) {
    if (planner->num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    strcpy(planner->accounts[planner->num_accounts].name, name);
    planner->accounts[planner->num_accounts].balance = balance;
    planner->num_accounts++;
}

// Function to add a transaction
void addTransaction(FinancePlanner* planner, const char* description, double amount, int account_index) {
    if (planner->num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    strcpy(planner->transactions[planner->num_transactions].description, description);
    planner->transactions[planner->num_transactions].amount = amount;
    planner->transactions[planner->num_transactions].account_index = account_index;
    planner->num_transactions++;
}

// Function to print the planner
void printPlanner(FinancePlanner* planner) {
    printf("Accounts:\n");
    for (int i = 0; i < planner->num_accounts; i++) {
        printf("%s: $%.2f\n", planner->accounts[i].name, planner->accounts[i].balance);
    }

    printf("\nTransactions:\n");
    for (int i = 0; i < planner->num_transactions; i++) {
        printf("%s: $%.2f (%s)\n", planner->transactions[i].description, planner->transactions[i].amount, planner->accounts[planner->transactions[i].account_index].name);
    }
}

// Main function
int main() {
    FinancePlanner planner;
    initPlanner(&planner);

    addAccount(&planner, "Checking", 1000.00);
    addAccount(&planner, "Savings", 5000.00);

    addTransaction(&planner, "Paycheck", 2000.00, 0);
    addTransaction(&planner, "Rent", -1000.00, 0);
    addTransaction(&planner, "Groceries", -200.00, 0);

    printPlanner(&planner);

    return 0;
}