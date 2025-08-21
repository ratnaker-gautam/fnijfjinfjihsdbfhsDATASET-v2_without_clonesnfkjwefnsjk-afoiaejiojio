//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct bank_account {
    int account_number;
    char account_holder[50];
    double balance;
    int transactions[100];
} bank_account;

void create_account(bank_account* account) {
    account->account_number = rand() % 1000000 + 1;
    account->account_holder[0] = '\0';
    account->balance = 0.0;
    for (int i = 0; i < 100; i++) {
        account->transactions[i] = 0;
    }
}

void deposit(bank_account* account, double amount) {
    account->balance += amount;
    printf("Deposited %.2f\n", amount);
}

void withdraw(bank_account* account, double amount) {
    if (amount <= account->balance) {
        account->balance -= amount;
        printf("Withdrawn %.2f\n", amount);
    } else {
        printf("Insufficient funds\n");
    }
}

void display_account(bank_account* account) {
    printf("Account Number: %d\n", account->account_number);
    printf("Account Holder: %s\n", account->account_holder);
    printf("Balance: %.2f\n", account->balance);
    printf("Transactions:\n");
    for (int i = 0; i < 100; i++) {
        printf("  %d: %d\n", i + 1, account->transactions[i]);
    }
}

int main() {
    srand(time(NULL));
    bank_account account;
    create_account(&account);
    display_account(&account);
    deposit(&account, 500);
    withdraw(&account, 300);
    display_account(&account);
    return 0;
}