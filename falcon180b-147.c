//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    float balance;
} Account;

typedef struct {
    Account from;
    Account to;
    float amount;
    char category[50];
    time_t timestamp;
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

void create_account(char* name) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = 0.0;
    num_accounts++;
}

int find_account(char* name) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void create_transaction(char* from_name, char* to_name, float amount, char* category) {
    int from_index = find_account(from_name);
    int to_index = find_account(to_name);

    if (from_index == -1 || to_index == -1) {
        printf("Invalid account name.\n");
        return;
    }

    Transaction transaction;
    strcpy(transaction.from.name, from_name);
    strcpy(transaction.to.name, to_name);
    transaction.from.balance -= amount;
    transaction.to.balance += amount;
    strcpy(transaction.category, category);
    time(&transaction.timestamp);
    transactions[num_transactions++] = transaction;
}

void display_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s %s %.2f %s %s\n", ctime(&transactions[i].timestamp), transactions[i].from.name, transactions[i].amount, transactions[i].to.name, transactions[i].category);
    }
}

void display_account_summary() {
    printf("\nAccount Summary:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

int main() {
    create_account("Checking");
    create_account("Savings");

    create_transaction("Checking", "Savings", 1000.00, "Initial Deposit");

    display_account_summary();
    display_transactions();

    return 0;
}