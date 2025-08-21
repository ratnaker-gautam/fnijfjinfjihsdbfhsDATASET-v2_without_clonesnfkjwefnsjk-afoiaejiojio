//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct BankAccount {
    int id;
    char name[50];
    int balance;
    int acc_type;
};

void initialize_account(struct BankAccount *account) {
    account->id = rand() % 1000;
    srand(time(NULL));
    strcpy(account->name, "Account ");
    strcat(account->name, "XXXXXX");
    account->balance = rand() % 100000;
    account->acc_type = 0;
}

void print_account(struct BankAccount *account) {
    printf("ID: %d\n", account->id);
    printf("Name: %s\n", account->name);
    printf("Balance: %d\n", account->balance);
    printf("Account Type: %d\n", account->acc_type);
}

void deposit(struct BankAccount *account, int amount) {
    account->balance += amount;
    printf("Deposited %d into account %d.\n", amount, account->id);
}

void withdraw(struct BankAccount *account, int amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
        printf("Withdrew %d from account %d.\n", amount, account->id);
    } else {
        printf("Insufficient funds in account %d.\n", account->id);
    }
}

int main() {
    struct BankAccount account;
    initialize_account(&account);
    print_account(&account);
    deposit(&account, 1000);
    print_account(&account);
    withdraw(&account, 500);
    print_account(&account);
    return 0;
}