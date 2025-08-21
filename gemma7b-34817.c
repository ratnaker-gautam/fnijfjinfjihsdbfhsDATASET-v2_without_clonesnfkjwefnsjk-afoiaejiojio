//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

typedef struct customer {
    char name[20];
    int account_number;
    double balance;
} customer;

customer customers[MAX_CUSTOMERS];

void deposit(int account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance += amount;
            printf("Deposit successful for account number %d.\n", account_number);
            return;
        }
    }

    printf("Error: Account number not found.\n");
}

void withdraw(int account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                printf("Withdrawal successful for account number %d.\n", account_number);
                return;
            } else {
                printf("Error: Insufficient funds for withdrawal.\n");
            }
        }
    }

    printf("Error: Account number not found.\n");
}

int main() {
    // Initialize customers
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].account_number = -1;
    }

    // Deposit and withdraw transactions
    deposit(123, 100);
    withdraw(123, 50);
    deposit(456, 200);
    withdraw(456, 100);

    // Print customer balances
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number != -1) {
            printf("Account number: %d, Balance: $%.2lf\n", customers[i].account_number, customers[i].balance);
        }
    }

    return 0;
}