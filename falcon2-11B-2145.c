//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define MAX_ACCOUNTS 10

typedef struct {
    int id;
    char name[50];
    double balance;
} Account;

Account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void add_account(const char* name, double balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        fprintf(stderr, "Too many accounts, cannot add more.\n");
        return;
    }

    Account new_account;
    new_account.id = num_accounts;
    strcpy(new_account.name, name);
    new_account.balance = balance;

    accounts[num_accounts++] = new_account;
}

void deposit(int account_id, double amount) {
    if (account_id < 0 || account_id >= num_accounts) {
        fprintf(stderr, "Invalid account number.\n");
        return;
    }

    accounts[account_id].balance += amount;
}

void withdraw(int account_id, double amount) {
    if (account_id < 0 || account_id >= num_accounts) {
        fprintf(stderr, "Invalid account number.\n");
        return;
    }

    if (amount > accounts[account_id].balance) {
        fprintf(stderr, "Insufficient funds.\n");
        return;
    }

    accounts[account_id].balance -= amount;
}

void display_account(int account_id) {
    if (account_id < 0 || account_id >= num_accounts) {
        fprintf(stderr, "Invalid account number.\n");
        return;
    }

    printf("Account %d:\n", account_id);
    printf("Name: %s\n", accounts[account_id].name);
    printf("Balance: %.2f\n", accounts[account_id].balance);
}

int main() {
    add_account("John Doe", 1000.00);
    add_account("Jane Smith", 500.00);
    add_account("Bob Johnson", 200.00);

    deposit(1, 500.00);
    withdraw(1, 200.00);
    display_account(1);

    return 0;
}