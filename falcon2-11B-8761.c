//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define MAX_ACCOUNT_NAME_LENGTH 10
#define MAX_TRANSACTION_LOG_LENGTH 50

struct account {
    char name[MAX_ACCOUNT_NAME_LENGTH];
    float balance;
    float interest;
    char transactions[MAX_TRANSACTION_LOG_LENGTH];
};

void create_account(struct account *account, char *name, float balance, float interest) {
    strcpy(account->name, name);
    account->balance = balance;
    account->interest = interest;
    account->transactions[0] = '\0';
}

void deposit(struct account *account, float amount) {
    if (strlen(account->transactions) > 0) {
        printf("Transaction %s - Deposit %f\n", account->transactions, amount);
    }
    account->balance += amount;
    sprintf(account->transactions, "%s - Deposit %f", account->transactions, amount);
}

void withdraw(struct account *account, float amount) {
    if (strlen(account->transactions) > 0) {
        printf("Transaction %s - Withdrawal %f\n", account->transactions, amount);
    }
    account->balance -= amount;
    sprintf(account->transactions, "%s - Withdrawal %f", account->transactions, amount);
}

void print_account(struct account *account) {
    printf("Name: %s\n", account->name);
    printf("Balance: %f\n", account->balance);
    printf("Transactions:\n");
    printf("  %s\n", account->transactions);
}

int main() {
    struct account my_account;
    create_account(&my_account, "John Doe", 1000.00, 0.05);
    deposit(&my_account, 500.00);
    withdraw(&my_account, 200.00);
    print_account(&my_account);
    return 0;
}