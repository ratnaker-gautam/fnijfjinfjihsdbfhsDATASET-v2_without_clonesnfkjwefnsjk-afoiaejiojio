//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    double balance;
} account_t;

typedef struct {
    char *name;
    double amount;
    account_t *from_account;
    account_t *to_account;
} transaction_t;

int main(int argc, char **argv) {
    // Create a few accounts
    account_t accounts[] = {
        {"Checking", 1000.0},
        {"Savings", 2000.0}
    };

    // Create a few transactions
    transaction_t transactions[] = {
        {"Transfer", 100.0, &accounts[0], &accounts[1]},
        {"Withdrawal", 200.0, &accounts[1], NULL}
    };

    // Print the initial balances
    printf("Initial balances:\n");
    for (int i = 0; i < sizeof(accounts) / sizeof(account_t); i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }

    // Process the transactions
    for (int i = 0; i < sizeof(transactions) / sizeof(transaction_t); i++) {
        // Transfer transactions
        if (strcmp(transactions[i].name, "Transfer") == 0) {
            transactions[i].from_account->balance -= transactions[i].amount;
            transactions[i].to_account->balance += transactions[i].amount;
        }
        // Withdrawal transactions
        else if (strcmp(transactions[i].name, "Withdrawal") == 0) {
            transactions[i].from_account->balance -= transactions[i].amount;
        }
    }

    // Print the final balances
    printf("\nFinal balances:\n");
    for (int i = 0; i < sizeof(accounts) / sizeof(account_t); i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }

    return 0;
}