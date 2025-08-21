//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 100

typedef struct {
    int account_number;
    char name[50];
    float balance;
} Account;

typedef struct {
    int transaction_number;
    int account_number;
    char type[10];
    float amount;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void create_account(int account_number, char *name, float balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;

    num_accounts++;
}

int find_account(int account_number) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            return i;
        }
    }

    return -1;
}

void deposit(int account_number, float amount) {
    int index = find_account(account_number);

    if (index == -1) {
        printf("Error: Account not found.\n");
        return;
    }

    accounts[index].balance += amount;

    char transaction_type[10] = "Deposit";
    create_transaction(index, transaction_type, amount);
}

void withdraw(int account_number, float amount) {
    int index = find_account(account_number);

    if (index == -1) {
        printf("Error: Account not found.\n");
        return;
    }

    if (accounts[index].balance < amount) {
        printf("Error: Insufficient balance.\n");
        return;
    }

    accounts[index].balance -= amount;

    char transaction_type[10] = "Withdrawal";
    create_transaction(index, transaction_type, amount);
}

void create_transaction(int account_index, char *type, float amount) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    transactions[num_transactions].transaction_number = num_transactions + 1;
    transactions[num_transactions].account_number = accounts[account_index].account_number;
    strcpy(transactions[num_transactions].type, type);
    transactions[num_transactions].amount = amount;

    num_transactions++;
}

void view_transactions(int account_number) {
    int index = find_account(account_number);

    if (index == -1) {
        printf("Error: Account not found.\n");
        return;
    }

    printf("Transactions for account %d:\n", accounts[index].account_number);

    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].account_number == accounts[index].account_number) {
            printf("%d. %s: $%.2f\n", transactions[i].transaction_number, transactions[i].type, transactions[i].amount);
        }
    }
}

int main() {
    create_account(123, "John Doe", 1000);
    deposit(123, 500);
    withdraw(123, 200);
    view_transactions(123);

    return 0;
}