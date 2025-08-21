//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    int account_number;
    char name[50];
    float balance;
};

struct transaction {
    int account_number;
    char type[10];
    float amount;
    char date[10];
};

void create_account(struct account* account, int account_number, char* name, float balance) {
    strcpy(account->name, name);
    account->account_number = account_number;
    account->balance = balance;
}

void deposit(struct account* account, float amount) {
    account->balance += amount;
}

void withdraw(struct account* account, float amount) {
    if (amount > account->balance) {
        printf("Insufficient funds\n");
    } else {
        account->balance -= amount;
    }
}

void display_account(struct account account) {
    printf("Account Number: %d\n", account.account_number);
    printf("Name: %s\n", account.name);
    printf("Balance: $%.2f\n", account.balance);
}

void create_transaction(struct transaction* transaction, int account_number, char* type, float amount, char* date) {
    strcpy(transaction->type, type);
    transaction->account_number = account_number;
    transaction->amount = amount;
    strcpy(transaction->date, date);
}

void display_transaction(struct transaction transaction) {
    printf("Transaction Type: %s\n", transaction.type);
    printf("Account Number: %d\n", transaction.account_number);
    printf("Amount: $%.2f\n", transaction.amount);
    printf("Date: %s\n", transaction.date);
}

int main() {
    struct account account1;
    create_account(&account1, 1, "John Doe", 1000);

    deposit(&account1, 500);
    display_account(account1);

    withdraw(&account1, 200);
    display_account(account1);

    struct transaction transaction1;
    create_transaction(&transaction1, 1, "Deposit", 500, "2022-01-01");
    display_transaction(transaction1);

    struct transaction transaction2;
    create_transaction(&transaction2, 1, "Withdrawal", 200, "2022-01-02");
    display_transaction(transaction2);

    return 0;
}