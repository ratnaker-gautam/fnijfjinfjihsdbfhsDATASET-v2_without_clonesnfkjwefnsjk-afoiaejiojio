//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100

typedef struct {
    char name[50];
    char account_number[20];
    int balance;
} Account;

Account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void create_account(const char *name, const char *account_number) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Max number of accounts reached.\n");
        return;
    }

    strcpy(accounts[num_accounts].name, name);
    strcpy(accounts[num_accounts].account_number, account_number);
    accounts[num_accounts].balance = 0;

    num_accounts++;
}

void deposit(int account_index, int amount) {
    if (account_index < 0 || account_index >= num_accounts) {
        printf("Error: Invalid account index.\n");
        return;
    }

    accounts[account_index].balance += amount;
}

void withdraw(int account_index, int amount) {
    if (account_index < 0 || account_index >= num_accounts) {
        printf("Error: Invalid account index.\n");
        return;
    }

    if (accounts[account_index].balance < amount) {
        printf("Error: Insufficient funds.\n");
        return;
    }

    accounts[account_index].balance -= amount;
}

void print_account(int account_index) {
    if (account_index < 0 || account_index >= num_accounts) {
        printf("Error: Invalid account index.\n");
        return;
    }

    printf("Account %s (%s)\n", accounts[account_index].account_number, accounts[account_index].name);
    printf("Current balance: %d\n", accounts[account_index].balance);
}

int main() {
    create_account("John Doe", "JD12345");
    create_account("Jane Doe", "JD67890");

    deposit(0, 1000);
    deposit(1, 500);

    printf("Account of John Doe:\n");
    print_account(0);

    withdraw(0, 200);

    printf("Account of John Doe after withdrawal:\n");
    print_account(0);

    return 0;
}