//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNT_LENGTH 50
#define MAX_CUSTOMER_LENGTH 50
#define MAX_BALANCE 100000

typedef struct {
    char name[MAX_CUSTOMER_LENGTH];
    char account[MAX_ACCOUNT_LENGTH];
    int balance;
} Account;

typedef struct {
    int account_count;
    Account accounts[MAX_ACCOUNT_LENGTH];
} BankingSystem;

void initialize_banking_system() {
    BankingSystem bankingSystem;
    bankingSystem.account_count = 0;
    for (int i = 0; i < MAX_ACCOUNT_LENGTH; i++) {
        bankingSystem.accounts[i].name[0] = '\0';
        bankingSystem.accounts[i].account[0] = '\0';
        bankingSystem.accounts[i].balance = 0;
    }
}

void add_customer(BankingSystem* bankingSystem, const char* name, const char* account) {
    if (bankingSystem->account_count >= MAX_ACCOUNT_LENGTH) {
        printf("No more customers can be added.\n");
        return;
    }

    strncpy(bankingSystem->accounts[bankingSystem->account_count].name, name, MAX_CUSTOMER_LENGTH);
    strncpy(bankingSystem->accounts[bankingSystem->account_count].account, account, MAX_ACCOUNT_LENGTH);
    bankingSystem->accounts[bankingSystem->account_count].balance = 0;

    bankingSystem->account_count++;
}

void withdraw(BankingSystem* bankingSystem, const char* account, int amount) {
    for (int i = 0; i < bankingSystem->account_count; i++) {
        if (strcmp(bankingSystem->accounts[i].account, account) == 0) {
            bankingSystem->accounts[i].balance -= amount;
            printf("Withdrawal of %d from account %s successful.\n", amount, account);
            return;
        }
    }

    printf("Account not found.\n");
}

void deposit(BankingSystem* bankingSystem, const char* account, int amount) {
    for (int i = 0; i < bankingSystem->account_count; i++) {
        if (strcmp(bankingSystem->accounts[i].account, account) == 0) {
            bankingSystem->accounts[i].balance += amount;
            printf("Deposit of %d to account %s successful.\n", amount, account);
            return;
        }
    }

    printf("Account not found.\n");
}

void display_balance(BankingSystem* bankingSystem, const char* account) {
    for (int i = 0; i < bankingSystem->account_count; i++) {
        if (strcmp(bankingSystem->accounts[i].account, account) == 0) {
            printf("Balance for account %s: %d\n", account, bankingSystem->accounts[i].balance);
            return;
        }
    }

    printf("Account not found.\n");
}

int main() {
    BankingSystem bankingSystem;
    initialize_banking_system(&bankingSystem);

    add_customer(&bankingSystem, "John", "12345678");
    add_customer(&bankingSystem, "Jane", "09876543");

    withdraw(&bankingSystem, "12345678", 1000);
    deposit(&bankingSystem, "09876543", 500);

    display_balance(&bankingSystem, "12345678");
    display_balance(&bankingSystem, "09876543");

    return 0;
}