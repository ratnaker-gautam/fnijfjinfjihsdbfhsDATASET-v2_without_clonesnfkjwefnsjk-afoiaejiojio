//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct transaction {
    char *description;
    float amount;
    int day, month, year;
};

struct account {
    char *name;
    float balance;
    struct transaction *transactions;
    int num_transactions;
};

void add_transaction(struct account *account, struct transaction *transaction) {
    account->transactions = realloc(account->transactions, (account->num_transactions + 1) * sizeof(struct transaction));
    account->transactions[account->num_transactions++] = *transaction;
    account->balance += transaction->amount;
}

void print_account(struct account *account) {
    printf("Account: %s\n", account->name);
    printf("Balance: %.2f\n", account->balance);
    for (int i = 0; i < account->num_transactions; i++) {
        printf("Transaction %d:\n", i + 1);
        printf("Description: %s\n", account->transactions[i].description);
        printf("Amount: %.2f\n", account->transactions[i].amount);
        printf("Date: %d/%d/%d\n", account->transactions[i].day, account->transactions[i].month, account->transactions[i].year);
    }
}

int main() {
    struct account *checking_account = malloc(sizeof(struct account));
    checking_account->name = "Checking Account";
    checking_account->balance = 1000.00;
    checking_account->transactions = NULL;
    checking_account->num_transactions = 0;

    struct transaction *transaction1 = malloc(sizeof(struct transaction));
    transaction1->description = "Deposit";
    transaction1->amount = 500.00;
    transaction1->day = 1;
    transaction1->month = 1;
    transaction1->year = 2023;

    add_transaction(checking_account, transaction1);

    struct transaction *transaction2 = malloc(sizeof(struct transaction));
    transaction2->description = "Withdrawal";
    transaction2->amount = 200.00;
    transaction2->day = 5;
    transaction2->month = 1;
    transaction2->year = 2023;

    add_transaction(checking_account, transaction2);

    print_account(checking_account);

    return 0;
}