//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNT_NUMBER 10
#define MAX_WITHDRAWAL 1000
#define MIN_DEPOSIT 10

typedef struct {
    int account_number;
    double balance;
} account_t;

account_t accounts[MAX_ACCOUNT_NUMBER];

void init_accounts() {
    int i;
    for (i = 0; i < MAX_ACCOUNT_NUMBER; i++) {
        accounts[i].account_number = i + 1;
        accounts[i].balance = 0;
    }
}

void deposit(int account_number, double amount) {
    if (amount < MIN_DEPOSIT) {
        fprintf(stderr, "Error: Deposit amount must be greater than %f\n", MIN_DEPOSIT);
        return;
    }
    if (account_number < 1 || account_number > MAX_ACCOUNT_NUMBER) {
        fprintf(stderr, "Error: Invalid account number\n");
        return;
    }
    accounts[account_number - 1].balance += amount;
    printf("Deposited %f to account %d\n", amount, account_number);
}

void withdraw(int account_number, double amount) {
    if (amount > accounts[account_number - 1].balance) {
        fprintf(stderr, "Error: Insufficient balance\n");
        return;
    }
    accounts[account_number - 1].balance -= amount;
    printf("Withdrawn %f from account %d\n", amount, account_number);
}

int main() {
    init_accounts();

    // Test cases
    deposit(1, 100);
    deposit(2, 50);
    withdraw(1, 50);
    withdraw(2, 20);

    return 0;
}