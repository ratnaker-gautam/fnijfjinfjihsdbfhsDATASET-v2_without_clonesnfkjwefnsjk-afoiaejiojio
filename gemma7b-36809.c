//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100

typedef struct Customer {
    char name[50];
    int account_number;
    double balance;
} Customer;

Customer customers[MAX_CUSTOMERS];

void deposit(int account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance += amount;
            printf("Deposit successful!\n");
            break;
        }
    }
}

void withdraw(int account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                printf("Withdrawal successful!\n");
            } else {
                printf("Insufficient funds.\n");
            }
            break;
        }
    }
}

void transfer(int from_account_number, int to_account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == from_account_number) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                for (int j = 0; j < MAX_CUSTOMERS; j++) {
                    if (customers[j].account_number == to_account_number) {
                        customers[j].balance += amount;
                        printf("Transfer successful!\n");
                        break;
                    }
                }
            } else {
                printf("Insufficient funds.\n");
            }
            break;
        }
    }
}

int main() {
    deposit(1234, 500);
    withdraw(1234, 200);
    transfer(1234, 5678, 100);

    return 0;
}