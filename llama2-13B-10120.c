//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_DEPOSIT 1000
#define MAX_WITHDRAW 500

typedef struct customer {
    char name[50];
    int account_number;
    double balance;
} customer;

typedef struct transaction {
    int amount;
    char type; // 'd' for deposit, 'w' for withdraw
} transaction;

customer customers[MAX_CUSTOMERS];
transaction transactions[MAX_CUSTOMERS];
int num_customers = 0;
double total_balance = 0;

void init_customers(void) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].balance = 0;
    }
}

void deposit_funds(int account_number, double amount) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance += amount;
            break;
        }
    }
}

void withdraw_funds(int account_number, double amount) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance -= amount;
            break;
        }
    }
}

void print_balances(void) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        printf("%d: %f\n", customers[i].account_number, customers[i].balance);
    }
}

int main(void) {
    init_customers();

    // Deposit funds
    deposit_funds(1, 500);
    deposit_funds(2, 300);

    // Withdraw funds
    withdraw_funds(1, 200);
    withdraw_funds(2, 400);

    // Print current balances
    print_balances();

    return 0;
}