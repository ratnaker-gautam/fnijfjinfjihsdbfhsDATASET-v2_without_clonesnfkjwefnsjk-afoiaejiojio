//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX 1000

struct account {
    char name[50];
    char type[50];
    double balance;
};

struct transaction {
    char description[100];
    char type[50];
    double amount;
    time_t date;
};

void add_account(struct account accounts[], int size, char name[], char type[], double balance) {
    strcpy(accounts[size].name, name);
    strcpy(accounts[size].type, type);
    accounts[size].balance = balance;
    size++;
}

void add_transaction(struct transaction transactions[], int size, char description[], char type[], double amount, time_t date) {
    strcpy(transactions[size].description, description);
    strcpy(transactions[size].type, type);
    transactions[size].amount = amount;
    transactions[size].date = date;
    size++;
}

void display_accounts(struct account accounts[], int size) {
    printf("Accounts:\n");
    for (int i = 0; i < size; i++) {
        printf("%s - %s - $%.2f\n", accounts[i].name, accounts[i].type, accounts[i].balance);
    }
}

void display_transactions(struct transaction transactions[], int size) {
    printf("\nTransactions:\n");
    for (int i = 0; i < size; i++) {
        printf("%s - %s - $%.2f - %s\n", transactions[i].description, transactions[i].type, transactions[i].amount, ctime(&transactions[i].date));
    }
}

int main() {
    struct account accounts[MAX];
    int account_size = 0;

    struct transaction transactions[MAX];
    int transaction_size = 0;

    add_account(accounts, account_size, "Romeo's Checking", "Checking", 1000.00);
    add_account(accounts, account_size, "Juliet's Savings", "Savings", 5000.00);

    add_transaction(transactions, transaction_size, "Salary", "Deposit", 2000.00, time(0));
    add_transaction(transactions, transaction_size, "Groceries", "Expense", 150.00, time(0));
    add_transaction(transactions, transaction_size, "Rent", "Expense", 800.00, time(0));

    display_accounts(accounts, account_size);
    display_transactions(transactions, transaction_size);

    return 0;
}