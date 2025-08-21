//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CUSTOMERS 10

typedef struct Customer {
    char name[50];
    int age;
    double balance;
} Customer;

Customer customers[MAX_CUSTOMERS];

void deposit(Customer *customer, double amount) {
    customer->balance += amount;
}

void withdraw(Customer *customer, double amount) {
    if (amount <= customer->balance) {
        customer->balance -= amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

int main() {
    int i;
    time_t t;

    // Initialize customers
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].name[0] = '\0';
        customers[i].age = 0;
        customers[i].balance = 0.0;
    }

    // Simulate transactions
    t = time(NULL);
    for (i = 0; i < 100; i++) {
        int customer_index = rand() % MAX_CUSTOMERS;
        double amount = rand() % 1000;
        char transaction_type = rand() % 2;

        switch (transaction_type) {
            case 0:
                deposit(&customers[customer_index], amount);
                break;
            case 1:
                withdraw(&customers[customer_index], amount);
                break;
        }

        printf("Time: %ld, Customer: %s, Transaction: %lf, Balance: %lf\n", t, customers[customer_index].name, amount, customers[customer_index].balance);
    }

    return 0;
}