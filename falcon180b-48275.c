//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    float balance;
} Account;

typedef struct {
    int account_index;
    char description[100];
    float amount;
    time_t date;
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

void add_account(char* name) {
    accounts[num_accounts].balance = 0.0;
    strcpy(accounts[num_accounts].name, name);
    num_accounts++;
}

void add_transaction(int account_index, char* description, float amount) {
    transactions[num_transactions].account_index = account_index;
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    time(&transactions[num_transactions].date);
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions(int account_index) {
    printf("Transactions for account '%s':\n", accounts[account_index].name);
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].account_index == account_index) {
            printf("%s: $%.2f (%s)\n", transactions[i].description, transactions[i].amount, ctime(&transactions[i].date));
        }
    }
}

int main() {
    srand(time(NULL));

    add_account("Checking");
    add_account("Savings");

    add_transaction(0, "Deposit", 1000.00);
    add_transaction(0, "Withdrawal", 200.00);
    add_transaction(1, "Transfer from Checking", 500.00);

    print_accounts();

    print_transactions(0);

    return 0;
}