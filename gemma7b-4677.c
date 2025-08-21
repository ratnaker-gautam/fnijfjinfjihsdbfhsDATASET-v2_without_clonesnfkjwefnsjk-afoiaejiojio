//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

typedef struct Customer {
    char name[50];
    int account_number;
    double balance;
} Customer;

Customer customers[MAX_CUSTOMERS];

void deposit(int customer_index, double amount) {
    customers[customer_index].balance += amount;
}

void withdraw(int customer_index, double amount) {
    if (amount <= customers[customer_index].balance) {
        customers[customer_index].balance -= amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

void transfer(int source_customer_index, int target_customer_index, double amount) {
    if (amount <= customers[source_customer_index].balance) {
        deposit(target_customer_index, amount);
        withdraw(source_customer_index, amount);
    } else {
        printf("Insufficient funds.\n");
    }
}

int main() {
    int i;

    // Create 10 customers
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].account_number = i + 1;
    }

    // Deposit money into customer accounts
    deposit(0, 1000);
    deposit(2, 500);

    // Withdraw money from customer accounts
    withdraw(1, 200);
    withdraw(0, 300);

    // Transfer money between customer accounts
    transfer(0, 2, 250);

    // Print customer account balances
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        printf("Customer: %s, Account Number: %d, Balance: %f\n", customers[i].name, customers[i].account_number, customers[i].balance);
    }

    return 0;
}