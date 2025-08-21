//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    int account_number;
    char name[50];
    double balance;
};

struct transaction {
    int account_number;
    char type[20];
    double amount;
};

struct bank {
    struct account accounts[100];
    int num_accounts;
    struct transaction transactions[1000];
    int num_transactions;
};

struct bank bank;

void create_account(int account_number, char *name, double balance) {
    struct account account;
    account.account_number = account_number;
    strcpy(account.name, name);
    account.balance = balance;
    bank.accounts[bank.num_accounts] = account;
    bank.num_accounts++;
}

void deposit(int account_number, double amount) {
    struct transaction transaction;
    transaction.account_number = account_number;
    strcpy(transaction.type, "deposit");
    transaction.amount = amount;
    bank.transactions[bank.num_transactions] = transaction;
    bank.num_transactions++;
    bank.accounts[account_number - 1].balance += amount;
}

void withdraw(int account_number, double amount) {
    struct transaction transaction;
    transaction.account_number = account_number;
    strcpy(transaction.type, "withdraw");
    transaction.amount = amount;
    bank.transactions[bank.num_transactions] = transaction;
    bank.num_transactions++;
    bank.accounts[account_number - 1].balance -= amount;
}

void transfer(int from_account_number, int to_account_number, double amount) {
    struct transaction transaction;
    transaction.account_number = from_account_number;
    strcpy(transaction.type, "transfer");
    transaction.amount = amount;
    bank.transactions[bank.num_transactions] = transaction;
    bank.num_transactions++;
    bank.accounts[from_account_number - 1].balance -= amount;
    bank.accounts[to_account_number - 1].balance += amount;
}

void print_account(int account_number) {
    struct account account = bank.accounts[account_number - 1];
    printf("Account Number: %d\n", account.account_number);
    printf("Name: %s\n", account.name);
    printf("Balance: %f\n", account.balance);
}

void print_all_accounts() {
    for (int i = 0; i < bank.num_accounts; i++) {
        print_account(i + 1);
        printf("\n");
    }
}

void print_all_transactions() {
    for (int i = 0; i < bank.num_transactions; i++) {
        struct transaction transaction = bank.transactions[i];
        printf("Account Number: %d\n", transaction.account_number);
        printf("Type: %s\n", transaction.type);
        printf("Amount: %f\n", transaction.amount);
        printf("\n");
    }
}

int main() {
    create_account(1, "John Doe", 1000);
    create_account(2, "Jane Doe", 2000);

    deposit(1, 500);
    withdraw(2, 300);
    transfer(1, 2, 200);

    print_all_accounts();
    print_all_transactions();

    return 0;
}