//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct customer {
    char name[50];
    int account_number;
    double balance;
} customer;

customer customers[100];
int num_customers = 0;

void add_customer(char *name, int account_number, double balance) {
    strcpy(customers[num_customers].name, name);
    customers[num_customers].account_number = account_number;
    customers[num_customers].balance = balance;
    num_customers++;
}

void print_customer(customer *customer) {
    printf("Name: %s\n", customer->name);
    printf("Account Number: %d\n", customer->account_number);
    printf("Balance: %.2f\n", customer->balance);
}

void print_all_customers() {
    for (int i = 0; i < num_customers; i++) {
        print_customer(&customers[i]);
        printf("\n");
    }
}

void deposit(int account_number, double amount) {
    for (int i = 0; i < num_customers; i++) {
        if (customers[i].account_number == account_number) {
            customers[i].balance += amount;
            printf("Deposit successful. New balance: %.2f\n", customers[i].balance);
            return;
        }
    }
    printf("Account number not found.\n");
}

void withdraw(int account_number, double amount) {
    for (int i = 0; i < num_customers; i++) {
        if (customers[i].account_number == account_number) {
            if (customers[i].balance >= amount) {
                customers[i].balance -= amount;
                printf("Withdrawal successful. New balance: %.2f\n", customers[i].balance);
                return;
            } else {
                printf("Insufficient funds.\n");
                return;
            }
        }
    }
    printf("Account number not found.\n");
}

int main() {
    add_customer("John Doe", 123456, 1000.00);
    add_customer("Jane Doe", 654321, 2000.00);
    add_customer("Bob Smith", 112233, 3000.00);

    print_all_customers();

    deposit(123456, 500.00);
    withdraw(654321, 1000.00);

    print_all_customers();

    return 0;
}