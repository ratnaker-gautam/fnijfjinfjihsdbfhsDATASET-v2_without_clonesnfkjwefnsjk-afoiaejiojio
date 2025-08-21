//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: detailed
#include <stdio.h>
#include <string.h>

#define MAX_CUSTOMERS 100

typedef struct Customer {
    char name[50];
    int account_number;
    double balance;
} Customer;

Customer customers[MAX_CUSTOMERS];

void create_customer(char *name, int account_number, double balance) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == 0) {
            strcpy(customers[i].name, name);
            customers[i].account_number = account_number;
            customers[i].balance = balance;
            return;
        }
    }
    printf("Error: Customer limit reached.\n");
}

void deposit(int account_number, double amount) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance += amount;
            printf("Deposit successful.\n");
            return;
        }
    }
    printf("Error: Customer not found.\n");
}

void withdraw(int account_number, double amount) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                printf("Withdrawal successful.\n");
                return;
            } else {
                printf("Error: Insufficient funds.\n");
            }
        }
    }
    printf("Error: Customer not found.\n");
}

void transfer(int from_account_number, int to_account_number, double amount) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == from_account_number) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                for (i = 0; i < MAX_CUSTOMERS; i++) {
                    if (customers[i].account_number == to_account_number) {
                        customers[i].balance += amount;
                        printf("Transfer successful.\n");
                        return;
                    }
                }
            } else {
                printf("Error: Insufficient funds.\n");
            }
        }
    }
    printf("Error: Customer not found.\n");
}

int main() {
    create_customer("John Doe", 1234, 1000);
    deposit(1234, 500);
    withdraw(1234, 200);
    transfer(1234, 5678, 200);
    printf("Balance: %f\n", customers[0].balance);
    return 0;
}