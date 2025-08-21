//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

struct account {
    char *name;
    double balance;
};

struct transaction {
    time_t date;
    char *description;
    double amount;
};

struct finance_planner {
    struct account accounts[MAX_ACCOUNTS];
    int num_accounts;
    struct transaction transactions[MAX_TRANSACTIONS];
    int num_transactions;
};

int main() {
    struct finance_planner planner;

    // Initialize the planner
    memset(&planner, 0, sizeof(struct finance_planner));

    // Create some accounts
    planner.accounts[0].name = strdup("Checking");
    planner.accounts[0].balance = 1000.00;
    planner.accounts[1].name = strdup("Savings");
    planner.accounts[1].balance = 2000.00;
    planner.num_accounts = 2;

    // Create some transactions
    time_t now = time(NULL);
    planner.transactions[0].date = now;
    planner.transactions[0].description = strdup("Deposit");
    planner.transactions[0].amount = 500.00;
    planner.transactions[1].date = now;
    planner.transactions[1].description = strdup("Withdrawal");
    planner.transactions[1].amount = 100.00;
    planner.num_transactions = 2;

    // Print the planner
    printf("Personal Finance Planner\n");
    for (int i = 0; i < planner.num_accounts; i++) {
        printf("Account %d: %s, Balance: %.2f\n", i + 1, planner.accounts[i].name, planner.accounts[i].balance);
    }
    for (int i = 0; i < planner.num_transactions; i++) {
        printf("Transaction %d: %s, Amount: %.2f\n", i + 1, planner.transactions[i].description, planner.transactions[i].amount);
    }

    // Free the allocated memory
    for (int i = 0; i < planner.num_accounts; i++) {
        free(planner.accounts[i].name);
    }
    for (int i = 0; i < planner.num_transactions; i++) {
        free(planner.transactions[i].description);
    }

    return 0;
}