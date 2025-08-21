//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    double balance;
    char transactions[10][100];
    int num_transactions;
} Account;

void initialize(Account *account, int id, const char *name) {
    strcpy(account->name, name);
    account->id = id;
    account->balance = 0.0;
    account->num_transactions = 0;
}

void deposit(Account *account, double amount) {
    account->balance += amount;
    char transaction[100];
    sprintf(transaction, "Deposit: %.2lf\n", amount);
    strcpy(account->transactions[account->num_transactions], transaction);
    account->num_transactions++;
}

void withdraw(Account *account, double amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
        char transaction[100];
        sprintf(transaction, "Withdraw: %.2lf\n", amount);
        strcpy(account->transactions[account->num_transactions], transaction);
        account->num_transactions++;
    } else {
        printf("Error: Insufficient balance.\n");
    }
}

void check_balance(const Account *account) {
    printf("ID: %d, Name: %s, Balance: %.2lf\n", account->id, account->name, account->balance);
}

void print_transactions(const Account *account) {
    printf("\nTransactions:\n");
    for (int i = 0; i < account->num_transactions; i++) {
        printf("%s", account->transactions[i]);
    }
}

int main() {
    Account my_account;
    initialize(&my_account, 1, "John Doe");

    int num_transactions = 5;
    for (int i = 0; i < num_transactions; i++) {
        if (i % 2 == 0) {
            deposit(&my_account, 50.50);
        } else {
            withdraw(&my_account, 25.25);
        }
    }

    check_balance(&my_account);
    print_transactions(&my_account);

    return 0;
}