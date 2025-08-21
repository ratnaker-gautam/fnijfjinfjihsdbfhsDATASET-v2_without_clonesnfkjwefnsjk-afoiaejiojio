//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_CUSTOMERS 10

typedef struct customer {
    char name[50];
    int account_number;
    double balance;
} customer;

customer customers[MAX_CUSTOMERS];

void deposit(int account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance += amount;
            printf("Deposit successful.\n");
            return;
        }
    }

    printf("Account not found.\n");
}

void withdraw(int account_number, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                printf("Withdrawal successful.\n");
                return;
            } else {
                printf("Insufficient funds.\n");
            }
        }
    }

    printf("Account not found.\n");
}

int main() {
    deposit(123, 50);
    withdraw(123, 20);
    withdraw(456, 10);

    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        printf("%s - Account number: %d, Balance: %.2lf\n", customers[i].name, customers[i].account_number, customers[i].balance);
    }

    return 0;
}