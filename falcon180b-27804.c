//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 100
#define MAX_NAME 100
#define MAX_AMOUNT 100

typedef struct {
    int account_number;
    char name[MAX_NAME];
    float balance;
} Account;

typedef struct {
    int account_number;
    char name[MAX_NAME];
    float amount;
    char type[MAX_NAME];
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

void create_account(int account_number, char* name, float balance) {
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

void deposit(int account_number, float amount) {
    int index = find_account(account_number);
    if (index!= -1) {
        accounts[index].balance += amount;
        strcpy(transactions[num_transactions].name, accounts[index].name);
        transactions[num_transactions].amount = amount;
        strcpy(transactions[num_transactions].type, "Deposit");
        num_transactions++;
    } else {
        printf("Account not found.\n");
    }
}

void withdraw(int account_number, float amount) {
    int index = find_account(account_number);
    if (index!= -1) {
        if (accounts[index].balance >= amount) {
            accounts[index].balance -= amount;
            strcpy(transactions[num_transactions].name, accounts[index].name);
            transactions[num_transactions].amount = amount;
            strcpy(transactions[num_transactions].type, "Withdrawal");
            num_transactions++;
        } else {
            printf("Insufficient balance.\n");
        }
    } else {
        printf("Account not found.\n");
    }
}

void print_accounts() {
    printf("Account Number\tName\tBalance\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d\t%s\t%.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("Name\tAmount\tType\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s\t%.2f\t%s\n", transactions[i].name, transactions[i].amount, transactions[i].type);
    }
}

int main() {
    create_account(12345, "John Doe", 1000);
    create_account(67890, "Jane Smith", 500);
    deposit(12345, 200);
    withdraw(67890, 50);
    print_accounts();
    print_transactions();
    return 0;
}