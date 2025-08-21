//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_BALANCE 10000

typedef struct {
    char name[50];
    int balance;
} account_t;

account_t* accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void init_accounts() {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i] = NULL;
    }
}

void create_account(char* name, int balance) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i] == NULL) {
            accounts[i] = (account_t*) malloc(sizeof(account_t));
            strcpy(accounts[i]->name, name);
            accounts[i]->balance = balance;
            break;
        }
    }
}

void deposit(int account_num, int amount) {
    account_t* account = accounts[account_num];
    if (account == NULL) {
        printf("Error: Account %d does not exist\n", account_num);
        return;
    }
    account->balance += amount;
    if (account->balance > MAX_BALANCE) {
        account->balance = MAX_BALANCE;
    }
}

void withdraw(int account_num, int amount) {
    account_t* account = accounts[account_num];
    if (account == NULL) {
        printf("Error: Account %d does not exist\n", account_num);
        return;
    }
    if (amount > account->balance) {
        printf("Error: Insufficient balance\n");
        return;
    }
    account->balance -= amount;
}

void check_balance(int account_num) {
    account_t* account = accounts[account_num];
    if (account == NULL) {
        printf("Error: Account %d does not exist\n", account_num);
        return;
    }
    printf("Account %d balance: %d\n", account_num, account->balance);
}

int main() {
    init_accounts();

    // Create accounts
    create_account("John Doe", 1000);
    create_account("Jane Doe", 500);

    // Deposit and withdraw money
    deposit(0, 200);
    deposit(1, 300);
    withdraw(0, 50);
    withdraw(1, 200);

    // Check balances
    check_balance(0);
    check_balance(1);

    return 0;
}