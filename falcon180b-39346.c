//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    int account_number;
    char name[50];
    float balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    float amount;
    char type[20];
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(int account_number, char* name, float balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }
    
    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    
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

void add_transaction(int account_number_from, int account_number_to, float amount, char* type) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }
    
    int index_from = find_account(account_number_from);
    if (index_from == -1) {
        printf("Error: Account not found.\n");
        return;
    }
    
    int index_to = find_account(account_number_to);
    if (index_to == -1) {
        printf("Error: Account not found.\n");
        return;
    }
    
    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].type, type);
    
    num_transactions++;
}

void print_account(int index) {
    if (index >= 0 && index < num_accounts) {
        printf("Account Number: %d\n", accounts[index].account_number);
        printf("Name: %s\n", accounts[index].name);
        printf("Balance: $%.2f\n\n", accounts[index].balance);
    } else {
        printf("Error: Account not found.\n");
    }
}

void print_transaction(int index) {
    if (index >= 0 && index < num_transactions) {
        printf("From Account Number: %d\n", transactions[index].account_number_from);
        printf("To Account Number: %d\n", transactions[index].account_number_to);
        printf("Amount: $%.2f\n", transactions[index].amount);
        printf("Type: %s\n\n", transactions[index].type);
    } else {
        printf("Error: Transaction not found.\n");
    }
}

int main() {
    add_account(12345, "John Doe", 1000.00);
    add_account(67890, "Jane Smith", 500.00);
    
    add_transaction(12345, 67890, 200.00, "Transfer");
    
    print_account(0);
    print_account(1);
    
    print_transaction(0);
    
    return 0;
}