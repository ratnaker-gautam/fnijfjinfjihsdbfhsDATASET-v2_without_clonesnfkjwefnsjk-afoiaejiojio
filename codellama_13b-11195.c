//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_AMOUNT 100000

typedef struct {
    char name[30];
    char account_number[10];
    double balance;
} account_t;

typedef struct {
    int account_id;
    double amount;
    char transaction_type;
} transaction_t;

account_t accounts[MAX_ACCOUNTS];
transaction_t transactions[MAX_TRANSACTIONS];

void init_accounts(int n) {
    for (int i = 0; i < n; i++) {
        accounts[i].balance = 0.0;
        accounts[i].account_number[0] = '\0';
        accounts[i].name[0] = '\0';
    }
}

void init_transactions(int n) {
    for (int i = 0; i < n; i++) {
        transactions[i].account_id = -1;
        transactions[i].amount = 0.0;
        transactions[i].transaction_type = '\0';
    }
}

void add_account(account_t *account) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number[0] == '\0') {
            strcpy(accounts[i].account_number, account->account_number);
            strcpy(accounts[i].name, account->name);
            accounts[i].balance = account->balance;
            return;
        }
    }
}

void add_transaction(transaction_t *transaction) {
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[i].account_id == -1) {
            transactions[i].account_id = transaction->account_id;
            transactions[i].amount = transaction->amount;
            transactions[i].transaction_type = transaction->transaction_type;
            return;
        }
    }
}

void print_account(account_t *account) {
    printf("%s %s %f\n", account->name, account->account_number, account->balance);
}

void print_transaction(transaction_t *transaction) {
    printf("%d %c %f\n", transaction->account_id, transaction->transaction_type, transaction->amount);
}

int main() {
    init_accounts(MAX_ACCOUNTS);
    init_transactions(MAX_TRANSACTIONS);

    account_t account1;
    strcpy(account1.name, "John Doe");
    strcpy(account1.account_number, "1234567890");
    account1.balance = 1000.0;

    account_t account2;
    strcpy(account2.name, "Jane Doe");
    strcpy(account2.account_number, "9876543210");
    account2.balance = 500.0;

    add_account(&account1);
    add_account(&account2);

    transaction_t transaction1;
    transaction1.account_id = 0;
    transaction1.transaction_type = 'D';
    transaction1.amount = 200.0;

    transaction_t transaction2;
    transaction2.account_id = 1;
    transaction2.transaction_type = 'W';
    transaction2.amount = 300.0;

    add_transaction(&transaction1);
    add_transaction(&transaction2);

    print_account(&account1);
    print_account(&account2);

    print_transaction(&transaction1);
    print_transaction(&transaction2);

    return 0;
}