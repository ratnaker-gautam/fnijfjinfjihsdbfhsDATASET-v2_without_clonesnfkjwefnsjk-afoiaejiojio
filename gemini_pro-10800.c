//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    double balance;
} account_t;

typedef struct {
    char name[50];
    double amount;
    char date[50];
    char description[200];
} transaction_t;

typedef struct {
    int num_accounts;
    account_t accounts[10];
    int num_transactions;
    transaction_t transactions[100];
} finance_planner_t;

finance_planner_t planner;

void add_account(char *name, double balance) {
    if (planner.num_accounts < 10) {
        strcpy(planner.accounts[planner.num_accounts].name, name);
        planner.accounts[planner.num_accounts].balance = balance;
        planner.num_accounts++;
    } else {
        printf("Error: Maximum number of accounts reached.\n");
    }
}

void add_transaction(char *name, double amount, char *date, char *description) {
    if (planner.num_transactions < 100) {
        strcpy(planner.transactions[planner.num_transactions].name, name);
        planner.transactions[planner.num_transactions].amount = amount;
        strcpy(planner.transactions[planner.num_transactions].date, date);
        strcpy(planner.transactions[planner.num_transactions].description, description);
        planner.num_transactions++;
    } else {
        printf("Error: Maximum number of transactions reached.\n");
    }
}

void print_accounts() {
    for (int i = 0; i < planner.num_accounts; i++) {
        printf("Account: %s, Balance: %.2f\n", planner.accounts[i].name, planner.accounts[i].balance);
    }
}

void print_transactions() {
    for (int i = 0; i < planner.num_transactions; i++) {
        printf("Transaction: %s, Amount: %.2f, Date: %s, Description: %s\n", planner.transactions[i].name, planner.transactions[i].amount, planner.transactions[i].date, planner.transactions[i].description);
    }
}

int main() {
    // Initialize the finance planner
    planner.num_accounts = 0;
    planner.num_transactions = 0;

    // Add some accounts
    add_account("Checking", 1000.00);
    add_account("Savings", 2000.00);
    add_account("Credit Card", -500.00);

    // Add some transactions
    add_transaction("Checking", -200.00, "2023-03-08", "Groceries");
    add_transaction("Savings", 500.00, "2023-03-10", "Deposit");
    add_transaction("Credit Card", -100.00, "2023-03-12", "Gas");

    // Print the accounts
    print_accounts();

    // Print the transactions
    print_transactions();

    return 0;
}