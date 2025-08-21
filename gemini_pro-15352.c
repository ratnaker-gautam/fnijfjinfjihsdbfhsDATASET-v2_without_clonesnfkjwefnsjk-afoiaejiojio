//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: scientific
#include <stdlib.h>
#include <stdio.h>

#define MAX_ACCOUNTS 10000
#define MAX_TRANSACTIONS 1000000
#define MAX_DEPOSIT 1000000
#define MAX_WITHDRAW 1000000

typedef struct {
    int account_id;
    double balance;
} Account;

typedef struct {
    int transaction_id;
    int account_id;
    double amount;
    char type; // 'D' for deposit, 'W' for withdraw
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

int main() {
    // Initialize the bank
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].account_id = i;
        accounts[i].balance = 0;
    }

    // Read the transactions from a file
    FILE *fp = fopen("transactions.txt", "r");
    if (fp == NULL) {
        perror("Error opening transactions file");
        return EXIT_FAILURE;
    }

    while (!feof(fp)) {
        Transaction t;
        fscanf(fp, "%d %d %lf %c", &t.transaction_id, &t.account_id, &t.amount, &t.type);
        transactions[num_transactions++] = t;
    }

    fclose(fp);

    // Process the transactions
    for (int i = 0; i < num_transactions; i++) {
        Transaction t = transactions[i];
        Account *account = &accounts[t.account_id];

        switch (t.type) {
            case 'D':
                account->balance += t.amount;
                break;
            case 'W':
                if (t.amount <= account->balance) {
                    account->balance -= t.amount;
                } else {
                    printf("Error: Insufficient funds for transaction %d\n", t.transaction_id);
                }
                break;
            default:
                printf("Error: Invalid transaction type for transaction %d\n", t.transaction_id);
                break;
        }
    }

    // Print the balances for each account
    for (int i = 0; i < num_accounts; i++) {
        printf("Account %d: $%.2f\n", accounts[i].account_id, accounts[i].balance);
    }

    return EXIT_SUCCESS;
}