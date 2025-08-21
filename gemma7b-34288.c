//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

struct customer {
    char name[50];
    int account_number;
    double balance;
};

struct customer customers[MAX_CUSTOMERS];

void add_customer(char *name, int account_number, double balance) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == 0) {
            strcpy(customers[i].name, name);
            customers[i].account_number = account_number;
            customers[i].balance = balance;
            return;
        }
    }

    printf("Error: Customer limit reached.\n");
}

void view_customer(int account_number) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            printf("Name: %s\n", customers[i].name);
            printf("Account Number: %d\n", customers[i].account_number);
            printf("Balance: %.2lf\n", customers[i].balance);
            return;
        }
    }

    printf("Error: Customer not found.\n");
}

void update_customer(int account_number, double new_balance) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance = new_balance;
            return;
        }
    }

    printf("Error: Customer not found.\n");
}

int main() {
    add_customer("John Doe", 123456, 1000.0);
    add_customer("Jane Doe", 654321, 2000.0);
    add_customer("Peter Pan", 984123, 3000.0);

    view_customer(123456);
    update_customer(654321, 2500.0);

    view_customer(654321);

    return 0;
}