//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 10

typedef struct Customer {
    char name[20];
    int age;
    double balance;
} Customer;

Customer customers[MAX_CUSTOMERS];

void deposit(char *name, double amount) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (strcmp(name, customers[i].name) == 0) {
            customers[i].balance += amount;
            printf("Deposit successful for %s. Balance: %.2lf\n", customers[i].name, customers[i].balance);
            return;
        }
    }

    printf("Error: Customer not found.\n");
}

void withdraw(char *name, double amount) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (strcmp(name, customers[i].name) == 0) {
            if (amount <= customers[i].balance) {
                customers[i].balance -= amount;
                printf("Withdrawal successful for %s. Balance: %.2lf\n", customers[i].name, customers[i].balance);
                return;
            } else {
                printf("Error: Insufficient funds.\n");
            }
        }
    }

    printf("Error: Customer not found.\n");
}

int main() {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].name[0] = '\0';
        customers[i].age = 0;
        customers[i].balance = 0.0;
    }

    deposit("John Doe", 100.0);
    deposit("Jane Doe", 200.0);
    withdraw("John Doe", 50.0);
    withdraw("Jane Doe", 100.0);

    return 0;
}