//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT 1000000

typedef struct {
    int account_number;
    char name[MAX_NAME_LENGTH];
    double balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    double amount;
    char type[MAX_NAME_LENGTH];
    time_t timestamp;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(int account_number, char* name, double balance) {
    accounts[num_accounts].account_number = account_number;
    strncpy(accounts[num_accounts].name, name, MAX_NAME_LENGTH);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

int get_account_number(char* name) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return accounts[i].account_number;
        }
    }
    return -1;
}

void add_transaction(int account_number_from, int account_number_to, double amount, char* type) {
    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    transactions[num_transactions].amount = amount;
    strncpy(transactions[num_transactions].type, type, MAX_NAME_LENGTH);
    time(&transactions[num_transactions].timestamp);
    num_transactions++;
}

void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("Transaction %d: ", i);
        printf("From account %d to account %d\n", transactions[i].account_number_from, transactions[i].account_number_to);
        printf("Type: %s\n", transactions[i].type);
        printf("Amount: $%.2f\n", transactions[i].amount);
        printf("Timestamp: %s\n\n", ctime(&transactions[i].timestamp));
    }
}

int main() {
    add_account(1, "John Doe", 1000);
    add_account(2, "Jane Smith", 2000);
    add_account(3, "Bob Johnson", 3000);

    add_transaction(1, 2, 500, "Transfer");
    add_transaction(2, 3, 1000, "Deposit");

    print_transactions();

    return 0;
}