//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    int account_number;
    char name[50];
    double balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    double amount;
    char description[100];
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0, num_transactions = 0;

void add_account(int account_number, char* name, double initial_balance) {
    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = initial_balance;
    num_accounts++;
}

int find_account(int account_number) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            return i;
        }
    }
    return -1;
}

void add_transaction(int account_number_from, int account_number_to, double amount, char* description) {
    int from_index = find_account(account_number_from);
    int to_index = find_account(account_number_to);

    if (from_index == -1 || to_index == -1) {
        printf("One or both accounts not found.\n");
        return;
    }

    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].description, description);
    num_transactions++;
}

void print_accounts() {
    printf("ACCOUNTS:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d - %s - $%.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTRANSACTIONS:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d -> %d - $%.2f - %s\n", transactions[i].account_number_from, transactions[i].account_number_to, transactions[i].amount, transactions[i].description);
    }
}

int main() {
    add_account(12345, "John Doe", 1000.00);
    add_account(67890, "Jane Smith", 5000.00);

    add_transaction(12345, 67890, 200.00, "Payment for services");
    add_transaction(67890, 12345, 1500.00, "Loan repayment");

    print_accounts();
    print_transactions();

    return 0;
}