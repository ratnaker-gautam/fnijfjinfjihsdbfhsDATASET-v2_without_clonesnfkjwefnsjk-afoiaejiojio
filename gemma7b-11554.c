//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_TRANSACTIONS 1000

typedef struct Customer {
    char name[50];
    int account_number;
    double balance;
    struct Transaction *transactions;
} Customer;

typedef struct Transaction {
    char description[200];
    double amount;
    struct Transaction *next;
} Transaction;

void create_customer(Customer **customer) {
    *customer = malloc(sizeof(Customer));
    (*customer)->balance = 0;
    (*customer)->transactions = NULL;
    (*customer)->account_number = rand() % MAX_CUSTOMERS;
    strcpy((*customer)->name, "Customer ");
    printf("Enter name: ");
    scanf("%s", (*customer)->name);
}

void deposit(Customer *customer) {
    double amount;
    printf("Enter deposit amount: ");
    scanf("%lf", &amount);
    customer->balance += amount;
    create_transaction(customer, "Deposit", amount);
}

void withdraw(Customer *customer) {
    double amount;
    printf("Enter withdrawal amount: ");
    scanf("%lf", &amount);
    if (amount <= customer->balance) {
        customer->balance -= amount;
        create_transaction(customer, "Withdrawal", -amount);
    } else {
        printf("Insufficient funds.\n");
    }
}

void create_transaction(Customer *customer, char *description, double amount) {
    Transaction *transaction = malloc(sizeof(Transaction));
    strcpy(transaction->description, description);
    transaction->amount = amount;
    transaction->next = customer->transactions;
    customer->transactions = transaction;
}

void print_account_statement(Customer *customer) {
    printf("Account Statement for %s (%d)\n", customer->name, customer->account_number);
    printf("Balance: $%.2lf\n", customer->balance);
    printf("Transactions:\n");
    for (Transaction *transaction = customer->transactions; transaction; transaction = transaction->next) {
        printf("%s - $%.2lf\n", transaction->description, transaction->amount);
    }
}

int main() {
    Customer *customer = NULL;
    create_customer(&customer);
    deposit(customer);
    withdraw(customer);
    print_account_statement(customer);
    return 0;
}