//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long account_number;
    char *name;
    double balance;
} account;

int main() {
    // Create an array of 100 accounts
    account accounts[100];

    // Initialize the accounts
    for (int i = 0; i < 100; i++) {
        accounts[i].account_number = i + 1;
        accounts[i].name = malloc(sizeof(char) * 20);
        sprintf(accounts[i].name, "Account %d", i + 1);
        accounts[i].balance = 0.0;
    }

    // Generate random transactions
    for (int i = 0; i < 10000; i++) {
        // Select a random account
        int account_index1 = rand() % 100;
        int account_index2 = rand() % 100;

        // Select a random amount
        double amount = (double)rand() / RAND_MAX * 1000.0;

        // Deposit or withdraw the amount
        if (rand() % 2 == 0) {
            accounts[account_index1].balance += amount;
            accounts[account_index2].balance -= amount;
        } else {
            accounts[account_index2].balance += amount;
            accounts[account_index1].balance -= amount;
        }
    }

    // Print the account balances
    for (int i = 0; i < 100; i++) {
        printf("Account %d: %.2f\n", accounts[i].account_number, accounts[i].balance);
    }

    // Free the memory allocated for the account names
    for (int i = 0; i < 100; i++) {
        free(accounts[i].name);
    }

    return 0;
}