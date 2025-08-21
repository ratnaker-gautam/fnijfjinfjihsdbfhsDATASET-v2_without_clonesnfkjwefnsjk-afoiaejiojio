//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_ACCOUNT_NUMBER 10

typedef struct Account {
    int account_number;
    char *name;
    double balance;
} Account;

Account accounts[MAX_ACCOUNT_NUMBER];

void create_account(int account_number, char *name, double balance) {
    accounts[account_number].account_number = account_number;
    accounts[account_number].name = name;
    accounts[account_number].balance = balance;
}

void deposit(int account_number, double amount) {
    accounts[account_number].balance += amount;
}

void withdraw(int account_number, double amount) {
    if (accounts[account_number].balance - amount >= 0) {
        accounts[account_number].balance -= amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

void transfer(int from_account_number, int to_account_number, double amount) {
    if (accounts[from_account_number].balance - amount >= 0) {
        accounts[from_account_number].balance -= amount;
        accounts[to_account_number].balance += amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

int main() {
    create_account(1, "John Doe", 1000);
    create_account(2, "Jane Doe", 500);
    create_account(3, "Bill Smith", 200);

    deposit(1, 500);
    withdraw(2, 200);
    transfer(1, 2, 200);

    for (int i = 0; i < MAX_ACCOUNT_NUMBER; i++) {
        printf("Account Number: %d, Name: %s, Balance: %lf\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }

    return 0;
}