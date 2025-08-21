//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: safe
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
    int transaction_id;
    char type[10];
    char description[100];
    float amount;
    int account_number;
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];

int num_accounts = 0;
int num_transactions = 0;

void create_account(int account_number, char* name, float balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].account_number = account_number;
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void deposit(int account_number, float amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            accounts[i].balance += amount;
            break;
        }
    }
}

void withdraw(int account_number, float amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
            } else {
                printf("Insufficient funds.\n");
            }
            break;
        }
    }
}

void transfer(int from_account_number, int to_account_number, float amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == from_account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                for (int j = 0; j < num_accounts; j++) {
                    if (accounts[j].account_number == to_account_number) {
                        accounts[j].balance += amount;
                        break;
                    }
                }
                create_transaction(from_account_number, to_account_number, "Transfer", amount);
                break;
            } else {
                printf("Insufficient funds.\n");
            }
        }
    }
}

void create_transaction(int account_number, int to_account_number, char* type, float amount) {
    strcpy(transactions[num_transactions].type, type);
    strcpy(transactions[num_transactions].description, "");
    transactions[num_transactions].account_number = account_number;
    transactions[num_transactions].amount = amount;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d - %s - $%.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d - %s - $%.2f - %s\n", transactions[i].transaction_id, transactions[i].type, transactions[i].amount, transactions[i].description);
    }
}

int main() {
    create_account(12345, "John Doe", 1000.00);
    create_account(67890, "Jane Smith", 500.00);
    deposit(12345, 200.00);
    withdraw(67890, 50.00);
    transfer(12345, 67890, 300.00);
    print_accounts();
    print_transactions();
    return 0;
}