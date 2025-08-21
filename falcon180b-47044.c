//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int account_number;
} account_t;

typedef struct {
    int account1;
    int account2;
    float amount;
    char type[MAX_NAME_LENGTH];
} transaction_t;

int num_accounts = 0;
account_t accounts[MAX_ACCOUNTS];

int num_transactions = 0;
transaction_t transactions[MAX_TRANSACTIONS];

void add_account(char* name, int account_number) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].account_number = account_number;
    num_accounts++;
}

int get_account_number(char* name) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return accounts[i].account_number;
        }
    }
    return -1;
}

void add_transaction(int account1, int account2, float amount, char* type) {
    transaction_t transaction;
    strcpy(transaction.type, type);
    transaction.account1 = account1;
    transaction.account2 = account2;
    transaction.amount = amount;
    transactions[num_transactions++] = transaction;
}

void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: ", transactions[i].type);
        printf("From account %d to account %d\n", transactions[i].account1, transactions[i].account2);
        printf("Amount: $%.2f\n\n", transactions[i].amount);
    }
}

int main() {
    add_account("John Doe", 12345);
    add_account("Jane Doe", 67890);

    add_transaction(12345, 67890, 1000.00, "Deposit");
    add_transaction(67890, 12345, 500.00, "Withdrawal");

    print_transactions();

    return 0;
}