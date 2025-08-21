//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define NUM_ACCOUNTS 10

typedef struct {
    int account_number;
    double balance;
    double interest_rate;
} Account;

void init_accounts(Account accounts[NUM_ACCOUNTS]) {
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].balance = 0.0;
        accounts[i].interest_rate = 0.0;
    }
}

void deposit(Account *account, double amount) {
    account->balance += amount;
}

void withdraw(Account *account, double amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

void print_account(const Account *account) {
    printf("Account Number: %d\n", account->account_number);
    printf("Balance: %.2f\n", account->balance);
    printf("Interest Rate: %.2f%%\n", account->interest_rate * 100);
}

void calculate_interest(Account *accounts) {
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].balance += accounts[i].balance * accounts[i].interest_rate;
    }
}

void print_highest_balance(const Account *accounts) {
    Account highest = accounts[0];

    for (int i = 1; i < NUM_ACCOUNTS; i++) {
        if (accounts[i].balance > highest.balance) {
            highest = accounts[i];
        }
    }

    print_account(&highest);
}

void print_all_accounts(const Account *accounts) {
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        print_account(&accounts[i]);
    }
}

int main() {
    Account accounts[NUM_ACCOUNTS];

    init_accounts(accounts);

    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].account_number = i + 1;
    }

    deposit(&accounts[0], 1000.0);
    deposit(&accounts[1], 500.0);
    accounts[2].interest_rate = 0.05;
    calculate_interest(accounts);

    printf("Highest Balance Account:\n");
    print_highest_balance(accounts);

    printf("\nAll Accounts:\n");
    print_all_accounts(accounts);

    return 0;
}