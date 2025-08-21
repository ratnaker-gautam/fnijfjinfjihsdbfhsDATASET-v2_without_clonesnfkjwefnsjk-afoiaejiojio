//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    double amount;
} transaction;

typedef struct {
    char* name;
    double balance;
    transaction** transactions;
    int num_transactions;
} account;

void add_transaction(account* acct, transaction* trans) {
    acct->transactions = realloc(acct->transactions, (acct->num_transactions + 1) * sizeof(transaction*));
    acct->transactions[acct->num_transactions++] = trans;
}

void print_account(account* acct) {
    printf("%s: %f\n", acct->name, acct->balance);
    for (int i = 0; i < acct->num_transactions; i++) {
        printf("  %s: %f\n", acct->transactions[i]->name, acct->transactions[i]->amount);
    }
}

int main() {
    account* checking = malloc(sizeof(account));
    checking->name = "Checking";
    checking->balance = 1000.0;
    checking->transactions = NULL;
    checking->num_transactions = 0;

    account* savings = malloc(sizeof(account));
    savings->name = "Savings";
    savings->balance = 2000.0;
    savings->transactions = NULL;
    savings->num_transactions = 0;

    transaction* trans1 = malloc(sizeof(transaction));
    trans1->name = "Deposit";
    trans1->amount = 500.0;

    add_transaction(checking, trans1);

    transaction* trans2 = malloc(sizeof(transaction));
    trans2->name = "Withdrawal";
    trans2->amount = -200.0;

    add_transaction(savings, trans2);

    print_account(checking);
    print_account(savings);

    return 0;
}