//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 10000
#define MAX_CUSTOMERS 1000

typedef struct {
    char name[50];
    int account_number;
    float balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    float amount;
    char description[100];
} Transaction;

typedef struct {
    char name[50];
    int customer_number;
    Account account;
} Customer;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

int num_customers = 0;
Customer customers[MAX_CUSTOMERS];

int add_account(char *name) {
    Account new_account;
    strcpy(new_account.name, name);
    new_account.account_number = num_accounts + 1;
    new_account.balance = 0.0;
    accounts[num_accounts] = new_account;
    num_accounts++;
    return TRUE;
}

int add_transaction(int account_number_from, int account_number_to, float amount, char *description) {
    Transaction new_transaction;
    new_transaction.account_number_from = account_number_from;
    new_transaction.account_number_to = account_number_to;
    new_transaction.amount = amount;
    strcpy(new_transaction.description, description);
    transactions[num_transactions] = new_transaction;
    num_transactions++;
    return TRUE;
}

int add_customer(char *name) {
    Customer new_customer;
    strcpy(new_customer.name, name);
    new_customer.customer_number = num_customers + 1;
    new_customer.account = accounts[0];
    customers[num_customers] = new_customer;
    num_customers++;
    return TRUE;
}

int main() {
    add_account("John Doe");
    add_account("Jane Smith");
    add_customer("John Doe");
    add_transaction(1, 2, 1000.0, "Transfer from John Doe to Jane Smith");
    return 0;
}