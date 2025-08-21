//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MAX_BALANCE 10000

typedef struct {
    char name[50];
    int balance;
} account_t;

account_t accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void insert_account(char *name, int balance);
void deposit(int account_no, int amount);
void withdraw(int account_no, int amount);
void check_balance(int account_no);
void overdraft_alert(int account_no);

int main() {
    srand(time(NULL));

    // Insert some initial accounts
    insert_account("John Doe", 5000);
    insert_account("Jane Doe", 2000);
    insert_account("Bob Smith", 8000);

    // Start the simulation
    while (1) {
        // Check for deposits
        for (int i = 0; i < MAX_ACCOUNTS; i++) {
            if (accounts[i].balance < 1000) {
                deposit(i, 1000);
            }
        }

        // Check for withdrawals
        for (int i = 0; i < MAX_ACCOUNTS; i++) {
            if (accounts[i].balance > 5000) {
                withdraw(i, 1000);
            }
        }

        // Check for overdrafts
        for (int i = 0; i < MAX_ACCOUNTS; i++) {
            if (accounts[i].balance < 0) {
                overdraft_alert(i);
            }
        }

        // Notify users of account balances
        for (int i = 0; i < MAX_ACCOUNTS; i++) {
            printf("Account %d: %d\n", i, accounts[i].balance);
        }

        // Sleep for a bit before continuing
        sleep(1);
    }

    return 0;
}

void insert_account(char *name, int balance) {
    int i;

    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (strcmp(accounts[i].name, name) != 0) {
            break;
        }
    }

    if (i == MAX_ACCOUNTS) {
        printf("Account already exists\n");
        return;
    }

    strcpy(accounts[i].name, name);
    accounts[i].balance = balance;
    num_accounts++;
}

void deposit(int account_no, int amount) {
    accounts[account_no].balance += amount;
    check_balance(account_no);
}

void withdraw(int account_no, int amount) {
    if (amount > accounts[account_no].balance) {
        printf("Insufficient balance\n");
        return;
    }

    accounts[account_no].balance -= amount;
    check_balance(account_no);
}

void check_balance(int account_no) {
    if (accounts[account_no].balance < 0) {
        overdraft_alert(account_no);
    }
}

void overdraft_alert(int account_no) {
    printf("Account %d: Overdraft alert! Balance: %d\n", account_no, accounts[account_no].balance);
}