//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    int account_number;
    char name[MAX_NAME_LENGTH];
    double balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    char description[MAX_NAME_LENGTH];
    double amount;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(int account_number, char* name, double balance) {
    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(int account_number_from, int account_number_to, char* description, double amount) {
    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d - %s - %.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d -> %d - %s - %.2f\n", transactions[i].account_number_from, transactions[i].account_number_to, transactions[i].description, transactions[i].amount);
    }
}

int main() {
    add_account(123456, "John Doe", 1000.00);
    add_account(789012, "Jane Smith", 5000.00);
    add_transaction(123456, 789012, "Payment", 200.00);
    add_transaction(789012, 123456, "Refund", 100.00);

    print_accounts();
    print_transactions();

    return 0;
}